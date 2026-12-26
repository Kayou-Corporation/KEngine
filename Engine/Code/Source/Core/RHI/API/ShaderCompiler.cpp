#include "RHI/API/ShaderCompiler.hpp"

#include <filesystem>
#include <map>

#include "RHI/API/DescriptorSet.hpp"

BEGIN_NAMESPACE_CORE
    std::string GetShaderName(const std::string& path)
{
    std::filesystem::path p(path);
    return p.stem().string();
}

std::string HashFile(const std::string& content, const std::string& entry)
{
    std::hash<std::string> strHash;
    size_t hash = strHash(content + entry);

    return std::to_string(hash);
}

void ShaderCompiler::Initialize(const std::string& mainShadersDir, const std::string& customShadersDir, bool recursiveSearch)
{
    createGlobalSession(m_globalSession.writeRef());

#if defined(KWINDOWS)
    constexpr uint8_t nbTargets = 2;
    slang::TargetDesc targets[nbTargets] = {};

    targets[0].format = SLANG_SPIRV;
    targets[0].profile = m_globalSession->findProfile("spirv_1_5");

    targets[1].format = SLANG_DXIL;
    targets[1].profile = m_globalSession->findProfile("sm_6_6");
#else
    constexpr uint8_t nbTargets = 1;
    slang::TargetDesc targets[nbTargets] = {};

    targets[0].format = SLANG_SPIRV;
    targets[0].profile = m_globalSession->findProfile("spirv_1_5");
#endif

    slang::CompilerOptionEntry options[1] = {};
    options[0].name = slang::CompilerOptionName::PreserveParameters;
    options[0].value.kind = slang::CompilerOptionValueKind::Int;
    options[0].value.intValue0 = 1;

    std::vector<const char*> searchPaths;
    const std::vector<std::string> mainPaths = recursiveSearch ? ListDirRecursive(mainShadersDir) : ListDir(mainShadersDir);
    for (const std::string& path : mainPaths)
        searchPaths.push_back(path.c_str());

    if (!customShadersDir.empty())
    {
        const std::vector<std::string> customPaths = recursiveSearch ? ListDirRecursive(customShadersDir) : ListDir(customShadersDir);
        for (const std::string& path : customPaths)
            searchPaths.push_back(path.c_str());
    }

    slang::SessionDesc desc = {};
    desc.targets = targets;
    desc.targetCount = nbTargets;
    desc.compilerOptionEntries = options;
    desc.compilerOptionEntryCount = 1;
    desc.searchPathCount = static_cast<SlangInt>(searchPaths.size());
    desc.searchPaths = searchPaths.data();

    m_globalSession->createSession(desc, m_session.writeRef());
}

ShaderData ShaderCompiler::Load(const std::string& file, const ShaderStage& stage, bool isGlobalLayout, bool usesGlobalLayout, RendererAPI rendererAPI) const
{
    ShaderData bin{};

	const std::string fullFile = "Engine/Assets/Shaders/" + file + ".slang";

    std::ifstream fileContent(fullFile, std::ios::binary);
    if (!CheckIsFileOpenOrValid(fileContent, fullFile))
        return bin;

    std::string content((std::istreambuf_iterator<char>(fileContent)), std::istreambuf_iterator<char>());

    std::string name = GetShaderName(fullFile);
    const std::string entry = ShaderStageToEntry(stage);
    const std::string hash = HashFile(content, entry);
    const std::string shaderPath = CacheShaderPath(hash, name, ".kshader");

    if (std::filesystem::exists(shaderPath))
    {
        std::ifstream sh(shaderPath, std::ios::binary);
        if (!CheckIsFileOpenOrValid(sh, shaderPath))
        {
            spdlog::error("Can't open file: {}", shaderPath);
            return {};
        }

        size_t reflectionSize;
        size_t spirvSize;
        size_t dxilSize;
        Core::Read(sh, reflectionSize);
        Core::Read(sh, spirvSize);
        Core::Read(sh, dxilSize);

        ReadReflectionData(sh, bin, isGlobalLayout, usesGlobalLayout);

        switch (rendererAPI)
        {
        case RendererAPI::Vulkan:
            bin.spirv.resize(spirvSize);
            sh.read(reinterpret_cast<char*>(bin.spirv.data()), static_cast<std::streamsize>(spirvSize));
            break;
#if defined (KWINDOWS)
        case RendererAPI::D3D12:
            if (dxilSize == SIZE_MAX || dxilSize <= 0)
            {
                spdlog::error("No shader generated for Direct3D: {}", name);
                return {};
            }
            bin.dxil.resize(dxilSize);
            sh.read(reinterpret_cast<char*>(bin.dxil.data()), static_cast<std::streamsize>(dxilSize));
            break;
#endif
        default:
            spdlog::error("Can't load shader for incorrect API");
        }

        return bin;
    }

    bin = Compile(fullFile, content, entry, stage, isGlobalLayout, usesGlobalLayout);

    const std::string shaderCacheDir = "Cache/Shaders";

    std::filesystem::create_directories(shaderCacheDir);

    for (auto& f : std::filesystem::directory_iterator(shaderCacheDir))
    {
        if (f.path().filename().string().starts_with(name))
            std::filesystem::remove(f.path());
    }

    std::ofstream s(shaderPath, std::ios::binary);
    if (CheckIsFileOpenOrValid(s, shaderPath))
    {
        WriteReflectionData(s, bin, isGlobalLayout, usesGlobalLayout);
        s.write(reinterpret_cast<char*>(bin.spirv.data()), bin.spirv.size());
#if defined(KWINDOWS)
        s.write(reinterpret_cast<char*>(bin.dxil.data()), bin.dxil.size());
#endif
    }

    return bin;
}

ShaderData ShaderCompiler::Compile(const std::string& file, const std::string& content, const std::string& entry, const ShaderStage& stage, bool isGlobalLayout, bool usesGlobalLayout) const
{
    ShaderData bin{};

    Slang::ComPtr<slang::IModule> slangModule;
    Slang::ComPtr<ISlangBlob> diagnostics;

    slangModule = m_session->loadModuleFromSourceString(file.c_str(), file.c_str(), content.c_str(), diagnostics.writeRef());

    if (diagnostics)
    {
        spdlog::error("Slang diagnostics for {}:\n{}", file, static_cast<const char*>(diagnostics->getBufferPointer()));
    }

    if (!slangModule)
    {
        spdlog::error("Failed to load module for shader {}", file);
        return {};
    }

    Slang::ComPtr<slang::IEntryPoint> entryPoint;
    SlangResult result = slangModule->findEntryPointByName(entry.c_str(), entryPoint.writeRef());

    if (SLANG_FAILED(result) || !entryPoint)
    {
        spdlog::error("Wrong entry point for shader {}: {}", file, entry);
        return {};
    }

    slang::IComponentType* components[] =
    {
        slangModule,
        entryPoint
    };

    Slang::ComPtr<slang::IComponentType> composedProgram;

    result = m_session->createCompositeComponentType(components, 2, composedProgram.writeRef(), diagnostics.writeRef());

    if (diagnostics)
    {
        spdlog::error("Slang compose diagnostics for {}:\n{}", file, static_cast<const char*>(diagnostics->getBufferPointer()));
    }

    if (SLANG_FAILED(result) || !composedProgram)
    {
        spdlog::error("Failed to compose program for shader {}", file);
        return {};
    }

    Slang::ComPtr<slang::IComponentType> linkedProgram;

    result = composedProgram->link(linkedProgram.writeRef(), diagnostics.writeRef());

    if (diagnostics)
    {
        spdlog::error("Slang link diagnostics for {}:\n{}", file, static_cast<const char*>(diagnostics->getBufferPointer()));
    }

    if (SLANG_FAILED(result) || !linkedProgram)
    {
        spdlog::error("Failed to link shader {}", file);
        return {};
    }

#if defined(KWINDOWS)
    constexpr int nbTargets = 2;
#else
    constexpr int nbTargets = 1;
#endif

    for (int target = 0; target < nbTargets; target++)
    {
        Slang::ComPtr<ISlangBlob> code;

        result = linkedProgram->getEntryPointCode(0, target, code.writeRef(), diagnostics.writeRef());

        if (diagnostics)
        {
            spdlog::error("Slang codegen diagnostics for {}:\n{}", file,  static_cast<const char*>(diagnostics->getBufferPointer()));
        }

        if (SLANG_FAILED(result) || !code)
        {
            spdlog::error("Failed to generate shader code for target {} in {}", target, file);
            continue;
        }

        uint8_t* data = (uint8_t*)code->getBufferPointer();
        size_t size = code->getBufferSize();

        if (!data || size == 0)
        {
            spdlog::error("Generated shader code is empty for {}", file);
            continue;
        }

#if defined(KWINDOWS)
        if (target == 0)
            bin.spirv.assign(data, data + size);
        else
            bin.dxil.assign(data, data + size);
#else
        bin.spirv.assign(data, data + size);
#endif
    }

    if (bin.spirv.empty())
    {
        spdlog::warn("SPIR-V compilation failed for {}", file);
    }

#if defined(KWINDOWS)
    if (bin.dxil.empty())
    {
        spdlog::warn("DXIL compilation failed for {}", file);
    }
#endif

	Reflect(bin, linkedProgram->getLayout(), stage, isGlobalLayout, usesGlobalLayout);

    return bin;
}

ShaderData ShaderCompiler::Reflect(ShaderData& bin, slang::ProgramLayout* layout, const ShaderStage& stage, bool isGlobalLayout, bool usesGlobalLayout) const
{
    // Reflect vertex input layout if this is a vertex shader
    if (stage == ShaderStage::Vertex)
    {
        bin.vertexAttributes = ReflectVertexInputs(layout);

        if (!bin.vertexAttributes.empty())
        {
            VertexBindingLayout binding{};
            binding.binding = 0;
            binding.stride = 0;
            binding.inputRate = VertexInputRate::PerVertex;

            for (const VertexAttributeLayout& attribute : bin.vertexAttributes)
            {
                binding.stride += GetFormatSize(attribute.format);
            }

            bin.vertexBindings.push_back(binding);
        }
    }

    bin.rawAttributes = GetShaderAttributes(layout);

    if (!isGlobalLayout && usesGlobalLayout)
        return bin;

    slang::TypeLayoutReflection* const globals = layout->getGlobalParamsTypeLayout();
    const uint32_t count = globals->getFieldCount();
    uint32_t trueSetCount = 0;

    std::map<uint32_t, RawDescriptorSet> descriptorMap;
    std::map<uint32_t, RawPushConstant> pushConstantMap;
    uint32_t pushConstantIdx = 0;

    for (uint32_t i = 0; i < count; ++i)
    {
        slang::VariableLayoutReflection* field = globals->getFieldByIndex(i);
        if (!field)
            continue;

        slang::TypeLayoutReflection* typeLayout = field->getTypeLayout();

        if (typeLayout->getKind() == slang::TypeReflection::Kind::ParameterBlock)
        {
            trueSetCount++;

            uint32_t setIndex = field->getBindingIndex();
            std::string setName = field->getName();
            std::vector<RawAttribute> attributes = GetVariableAttributes(field);

            RawDescriptorSet &descriptorSet = descriptorMap[setIndex];
            descriptorSet.index = setIndex;
            descriptorSet.name = setName;
            descriptorSet.rawAttributes = attributes;

            slang::TypeLayoutReflection *elementTypeLayout = typeLayout->getElementTypeLayout();
            const uint32_t bindingCount = elementTypeLayout->getFieldCount();

            descriptorSet.bindings.reserve(bindingCount);
            for (uint32_t j = 0; j < bindingCount; ++j)
            {
                slang::VariableLayoutReflection *subField = elementTypeLayout->getFieldByIndex(j);
                if (!subField)
                    continue;

                slang::TypeLayoutReflection *subTypeLayout = subField->getTypeLayout();

                const uint32_t bindingIndex = subField->getBindingIndex();
                const slang::BindingType bindingType = subTypeLayout->getBindingRangeType(0);

                uint32_t descriptorCount = 1;
                SlangResourceShape bindingShape = subTypeLayout->getType()->getResourceShape();

                bool boundlessBinding = false;
                if (subTypeLayout->getKind() == slang::TypeReflection::Kind::Array)
                {
                    slang::TypeLayoutReflection *arrayElementLayout = subTypeLayout->getElementTypeLayout();
                    if (arrayElementLayout)
                    {
                        bindingShape = arrayElementLayout->getType()->getResourceShape();
                    }

                    size_t elementCount = subTypeLayout->getElementCount();
                    if (elementCount == 0 || elementCount == SLANG_UNBOUNDED_SIZE)
                    {
                        descriptorCount = MAX_DESCRIPTORSETARRAY_SIZE;
                        boundlessBinding = true;
                    }
                    else
                    {
                        descriptorCount = static_cast<uint32_t>(elementCount);
                    }
                }

                std::string bindingName = subField->getName();

                RawDescriptorSetBinding binding{};
                binding.index = bindingIndex;
                binding.type = TranslateToRHI(bindingType, bindingShape);
                binding.dataSize = GetDataSize(subTypeLayout);
                binding.count = descriptorCount;
                binding.stage = isGlobalLayout ? ShaderStage::All : stage;
                binding.name = bindingName;
                binding.isBindlessArray = boundlessBinding;
                binding.rawAttributes = GetVariableAttributes(subField);

                descriptorSet.bindings.push_back(binding);
            }
        }
        else if (typeLayout->getBindingRangeCount() > 0 && typeLayout->getBindingRangeType(0) == slang::BindingType::PushConstant)
        {
            std::string name = field->getName();

            slang::TypeLayoutReflection* elementTypeLayout = typeLayout->getElementTypeLayout();
            if (!elementTypeLayout)
                elementTypeLayout = typeLayout;

            uint32_t size = static_cast<uint32_t>(elementTypeLayout->getSize());
            uint32_t offset = static_cast<uint32_t>(field->getOffset());
            std::vector<RawAttribute> attributes = GetVariableAttributes(field);

            RawPushConstant& pushConstant = pushConstantMap[pushConstantIdx];
            pushConstant.name = name;
            pushConstant.size = size;
            pushConstant.offset = offset;
            pushConstant.stage = isGlobalLayout ? ShaderStage::All : stage;
            pushConstant.rawAttributes = attributes;

            pushConstantIdx++;

            const uint32_t subFieldCount = elementTypeLayout->getFieldCount();
            for (uint32_t j = 0; j < subFieldCount; ++j)
            {
                slang::VariableLayoutReflection* subField = elementTypeLayout->getFieldByIndex(j);
                if (!subField)
                    continue;

                std::string subfieldName = subField->getName();
                uint32_t subfieldOffset = static_cast<uint32_t>(subField->getOffset(SLANG_PARAMETER_CATEGORY_UNIFORM));
                uint32_t subfieldSize = static_cast<uint32_t>(subField->getTypeLayout()->getSize(SLANG_PARAMETER_CATEGORY_UNIFORM));
                ShaderDataType type = GetFormatFromSlangType(subField);
                std::vector<RawAttribute> subfieldAttributes = GetVariableAttributes(subField);

                RawPushConstantBinding pushConstantBinding;
                pushConstantBinding.name = subfieldName;
                pushConstantBinding.offset = subfieldOffset;
                pushConstantBinding.size = subfieldSize;
                pushConstantBinding.type = type;
                pushConstantBinding.rawAttributes = subfieldAttributes;

                pushConstant.bindings.push_back(pushConstantBinding);
            }
        }
        // TODO : Probably rework this, not sure it work with descriptor architecture rework, currently not use in shader
        /*else if (typeLayout->getKind() == slang::TypeReflection::Kind::Array)
        {
            trueSetCount++;

            uint32_t setIndex = field->getBindingSpace();
            uint32_t bindingIndex = field->getBindingIndex();
            std::string bindingName = field->getName();

            Descriptor& descriptorSet = descriptorMap[setIndex];
            descriptorSet.index = setIndex;
            descriptorSet.name = bindingName;
            // TODO : Currently refactor so not sure how to use this ?
            //descriptorSet.boundless = true;

            slang::TypeLayoutReflection* elementTypeLayout = typeLayout->getElementTypeLayout();

            const slang::BindingType bindingType = elementTypeLayout->getBindingRangeType(0);
            const SlangResourceShape bindingShape = elementTypeLayout->getType()->getResourceShape();

            size_t elementCount = typeLayout->getElementCount();
            uint32_t descriptorCount = (elementCount > 0 && elementCount != SLANG_UNBOUNDED_SIZE)
                                       ? static_cast<uint32_t>(elementCount)
                                       : MAX_DESCRIPTORSETARRAY_SIZE;

            Binding binding{};
            binding.index = bindingIndex;
            binding.type = TranslateToRHI(bindingType, bindingShape);
            binding.count = descriptorCount;
            binding.stage = isGlobalLayout ? ShaderStage::All : stage;
            binding.name = bindingName;

            descriptorSet.bindings.push_back(binding);
        }*/
    }

    std::vector<RawDescriptorSet> descriptors;
    descriptors.reserve(trueSetCount);
    for (auto& [fst, snd] : descriptorMap)
    {
        descriptors.push_back(snd);
    }

    std::vector<RawPushConstant> pushConstants;
    pushConstants.reserve(pushConstantIdx);
    for (auto& [fst, snd] : pushConstantMap)
    {
        pushConstants.push_back(snd);
    }

    bin.descriptors = std::move(descriptors);
    bin.pushConstants = std::move(pushConstants);

    return bin;
}

std::vector<VertexAttributeLayout> ShaderCompiler::ReflectVertexInputs(slang::ProgramLayout* layout)
{
    std::vector<VertexAttributeLayout> attributes;

    if (!layout)
        return attributes;

    slang::EntryPointReflection* entryPointLayout = layout->getEntryPointByIndex(0);
    if (!entryPointLayout)
        return attributes;

    uint32_t paramCount = entryPointLayout->getParameterCount();
    if (paramCount == 0)
        return attributes;

    slang::VariableLayoutReflection* param = entryPointLayout->getParameterByIndex(0);
    if (!param)
        return attributes;

    slang::TypeLayoutReflection* paramTypeLayout = param->getTypeLayout();
    if (!paramTypeLayout)
        return attributes;

    uint32_t fieldCount = paramTypeLayout->getFieldCount();
    uint32_t currentOffset = 0;

    for (uint32_t i = 0; i < fieldCount; ++i)
    {
        slang::VariableLayoutReflection* field = paramTypeLayout->getFieldByIndex(i);
        if (!field)
            continue;

        slang::TypeLayoutReflection* fieldTypeLayout = field->getTypeLayout();
        if (!fieldTypeLayout)
            continue;

        //const char* semantic = field->getSemanticName();
        uint32_t location = i;

        VertexAttributeLayout attr;
        attr.location = location;
        attr.binding = 0;
        attr.offset = currentOffset;
        attr.format = GetFormatFromSlangType(fieldTypeLayout);
        attr.name = field->getName();

        attributes.push_back(attr);

        currentOffset += GetFormatSize(attr.format);
    }

    return attributes;
}

std::vector<RawAttribute> ShaderCompiler::GetShaderAttributes(slang::ProgramLayout* layout) const
{
    if (layout == nullptr)
    {
        spdlog::error("ShaderCompiler::GetShaderAttributes: layout is nullptr");
        return {};
    }

    slang::EntryPointReflection* entryPoint = layout->getEntryPointByIndex(0);
    if (!entryPoint)
        return {};

    slang::FunctionReflection* funcReflection = entryPoint->getFunction();
    if (!funcReflection)
        return {};

    std::vector<RawAttribute> attributes;
    const unsigned attrCount = funcReflection->getUserAttributeCount();
    attributes.reserve(attrCount);

    for (unsigned i = 0; i < attrCount; ++i)
    {
        slang::UserAttribute* attr = funcReflection->getUserAttributeByIndex(i);
        if (!attr)
            continue;

        RawAttribute raw{};
        raw.nameHash = HashString(attr->getName());

        const unsigned argCount = attr->getArgumentCount();
        raw.argCount = static_cast<uint8_t>(argCount > 4 ? 4 : argCount);

        for (uint8_t a = 0; a < raw.argCount; ++a)
        {
            slang::TypeReflection* argType = attr->getArgumentType(a);
            int32_t intVal = 0;
            float floatVal = 0.0f;
            size_t strLen = 0;

            if (argType &&
                argType->getKind() == slang::TypeReflection::Kind::Scalar &&
                argType->getScalarType() == slang::TypeReflection::Bool)
            {
                if (SLANG_SUCCEEDED(attr->getArgumentValueInt(a, &intVal)))
                {
                    raw.args[a].type = AttributeArg::Type::Bool;
                    raw.args[a].b = (intVal != 0);
                }
            }
            else if (SLANG_SUCCEEDED(attr->getArgumentValueInt(a, &intVal)))
            {
                raw.args[a].type = AttributeArg::Type::Int;
                raw.args[a].i = intVal;
            }
            else if (SLANG_SUCCEEDED(attr->getArgumentValueFloat(a, &floatVal)))
            {
                raw.args[a].type = AttributeArg::Type::Float;
                raw.args[a].f = floatVal;
            }
            else if (const char* strVal = attr->getArgumentValueString(a, &strLen))
            {
                raw.args[a].type = AttributeArg::Type::StringHash;
                raw.args[a].stringHash = HashString(std::string_view(strVal, strLen));
            }
        }

        attributes.push_back(raw);
    }

    return attributes;
}

std::vector<RawAttribute> ShaderCompiler::GetVariableAttributes(slang::VariableLayoutReflection *field) const
{
if (!field)
        return {};

    slang::VariableReflection* varReflection = field->getVariable();
    if (!varReflection)
        return {};

    std::vector<RawAttribute> attributes;
    const unsigned attrCount = varReflection->getUserAttributeCount();
    attributes.reserve(attrCount);

    for (unsigned i = 0; i < attrCount; ++i)
    {
        slang::UserAttribute* attr = varReflection->getUserAttributeByIndex(i);
        if (!attr)
            continue;

        RawAttribute raw{};
        raw.nameHash = HashString(attr->getName());

        const unsigned argCount = attr->getArgumentCount();
        raw.argCount = static_cast<uint8_t>(argCount > 4 ? 4 : argCount);

        for (uint8_t a = 0; a < raw.argCount; ++a)
        {
            slang::TypeReflection* argType = attr->getArgumentType(a);
            int32_t intVal = 0;
            float floatVal = 0.0f;
            size_t strLen = 0;

            if (argType &&
                argType->getKind() == slang::TypeReflection::Kind::Scalar &&
                argType->getScalarType() == slang::TypeReflection::Bool)
            {
                if (SLANG_SUCCEEDED(attr->getArgumentValueInt(a, &intVal)))
                {
                    raw.args[a].type = AttributeArg::Type::Bool;
                    raw.args[a].b = (intVal != 0);
                }
            }
            else if (SLANG_SUCCEEDED(attr->getArgumentValueInt(a, &intVal)))
            {
                raw.args[a].type = AttributeArg::Type::Int;
                raw.args[a].i = intVal;
            }
            else if (SLANG_SUCCEEDED(attr->getArgumentValueFloat(a, &floatVal)))
            {
                raw.args[a].type = AttributeArg::Type::Float;
                raw.args[a].f = floatVal;
            }
            else if (const char* strVal = attr->getArgumentValueString(a, &strLen))
            {
                raw.args[a].type = AttributeArg::Type::StringHash;
                raw.args[a].stringHash = HashString(std::string_view(strVal, strLen));
            }
        }

        attributes.push_back(raw);
    }

    return attributes;
}

void ShaderCompiler::WriteReflectionData(std::ofstream& out, const ShaderData& bin, bool isGlobalLayout, bool usesGlobalLayout) const
{
    WriteReflectionDataSize(out, bin);
    WriteShaderAttributes(out, bin);

    WriteVertexAttributes(out, bin.vertexAttributes);
    WriteVertexBindings(out, bin.vertexBindings);

    if (!isGlobalLayout && usesGlobalLayout)
        return;

    WriteDescriptors(out, bin.descriptors);
    WritePushConstants(out, bin.pushConstants);
}

void ShaderCompiler::WriteReflectionDataSize(std::ofstream & out, const ShaderData & bin) const
{
    size_t totalSize = 0;
    size_t spirvSize = bin.spirv.size();
    size_t dxilSize = bin.dxil.size();

    // bin.rawAttributes
    totalSize += WriteReflectionAttributesSize(bin.rawAttributes);

    // bin.descriptors
    totalSize += sizeof(uint32_t); // descriptorCount
    for (const RawDescriptorSet& desc : bin.descriptors)
    {
        totalSize += sizeof(desc.index);
        totalSize += sizeof(uint32_t); // nameLen
        totalSize += desc.name.size();

        totalSize += sizeof(uint32_t); // bindingCount
        for (const RawDescriptorSetBinding& binding : desc.bindings)
        {
            totalSize += sizeof(binding.index);
            totalSize += sizeof(uint32_t); // nameLen
            totalSize += binding.name.size();
            totalSize += sizeof(binding.type);
            totalSize += sizeof(binding.dataSize);
            totalSize += sizeof(binding.stage);
            totalSize += sizeof(binding.count);
            totalSize += sizeof(binding.isBindlessArray);
            totalSize += WriteReflectionAttributesSize(binding.rawAttributes);
        }

        totalSize += WriteReflectionAttributesSize(desc.rawAttributes);
    }

    // bin.pushConstants
    totalSize += sizeof(uint32_t); // pushConstantCount
    for (const RawPushConstant& pc : bin.pushConstants)
    {
        totalSize += sizeof(uint32_t); // nameLen
        totalSize += pc.name.size();
        totalSize += sizeof(pc.size);
        totalSize += sizeof(pc.offset);
        totalSize += sizeof(pc.stage);

        totalSize += sizeof(uint32_t); // bindingsCount
        for (const RawPushConstantBinding& pcb : pc.bindings)
        {
            totalSize += sizeof(uint32_t); // nameLen
            totalSize += pcb.name.size();
            totalSize += sizeof(pcb.type);
            totalSize += sizeof(pcb.size);
            totalSize += sizeof(pcb.offset);
            totalSize += WriteReflectionAttributesSize(pcb.rawAttributes);
        }

        totalSize += WriteReflectionAttributesSize(pc.rawAttributes);
    }

    // bin.vertexAttributes
    totalSize += sizeof(uint32_t); // vertexAttributeCount
    for (const VertexAttributeLayout& va : bin.vertexAttributes)
    {
        totalSize += sizeof(va.location);
        totalSize += sizeof(va.binding);
        totalSize += sizeof(va.offset);
        totalSize += sizeof(va.format);
        totalSize += sizeof(uint32_t); // nameLen
        totalSize += va.name.size();
    }

    // bin.vertexBindings
    totalSize += sizeof(uint32_t); // vertexBindingCount
    for (const VertexBindingLayout& vb : bin.vertexBindings)
    {
        totalSize += sizeof(vb.binding);
        totalSize += sizeof(vb.stride);
        totalSize += sizeof(vb.inputRate);
    }

    Core::Write(out, totalSize);
    Core::Write(out, spirvSize);
#if defined(KWINDOWS)
    Core::Write(out, dxilSize);
#else
    Core::Write(out, SIZE_MAX);
#endif
}

size_t ShaderCompiler::WriteReflectionAttributesSize(const std::vector<RawAttribute> &attributes) const
{
    size_t size = sizeof(uint32_t);

    for (const RawAttribute& attr : attributes)
    {
        size += sizeof(attr.nameHash);
        size += sizeof(attr.argCount);

        for (uint8_t i = 0; i < attr.argCount; ++i)
        {
            size += sizeof(uint8_t);
            switch (attr.args[i].type)
            {
                case AttributeArg::Type::Bool:       size += sizeof(bool); break;
                case AttributeArg::Type::Int:        size += sizeof(int32_t); break;
                case AttributeArg::Type::Float:      size += sizeof(float); break;
                case AttributeArg::Type::StringHash: size += sizeof(uint32_t); break;
                default: break;
            }
        }
    }

    return size;
}

void ShaderCompiler::WriteShaderAttributes(std::ofstream &out, const ShaderData &bin) const
{
    uint32_t attributesCount = static_cast<uint32_t>(bin.rawAttributes.size());
    Core::Write(out, attributesCount);

    for (const RawAttribute& attribute : bin.rawAttributes)
    {
        Core::Write(out, attribute.nameHash);
        Core::Write(out, attribute.argCount);

        for (uint8_t i = 0; i < attribute.argCount; ++i)
        {
            const AttributeArg& arg = attribute.args[i];
            Core::Write(out, static_cast<uint8_t>(arg.type));

            switch (arg.type)
            {
                case AttributeArg::Type::Bool:       Core::Write(out, arg.b); break;
                case AttributeArg::Type::Int:        Core::Write(out, arg.i); break;
                case AttributeArg::Type::Float:      Core::Write(out, arg.f); break;
                case AttributeArg::Type::StringHash: Core::Write(out, arg.stringHash); break;
                default: break;
            }
        }
    }
}

void ShaderCompiler::WriteVariableAttributes(std::ofstream &out, const std::vector<RawAttribute> &attributes) const
{
    uint32_t count = static_cast<uint32_t>(attributes.size());
    Core::Write(out, count);

    for (const RawAttribute& attribute : attributes)
    {
        Core::Write(out, attribute.nameHash);
        Core::Write(out, attribute.argCount);

        for (uint8_t i = 0; i < attribute.argCount; ++i)
        {
            const AttributeArg& arg = attribute.args[i];
            Core::Write(out, static_cast<uint8_t>(arg.type));

            switch (arg.type)
            {
                case AttributeArg::Type::Bool:       Core::Write(out, arg.b); break;
                case AttributeArg::Type::Int:        Core::Write(out, arg.i); break;
                case AttributeArg::Type::Float:      Core::Write(out, arg.f); break;
                case AttributeArg::Type::StringHash: Core::Write(out, arg.stringHash); break;
                default: break;
            }
        }
    }
}

void ShaderCompiler::WriteDescriptors(std::ofstream& out, const std::vector<RawDescriptorSet>& descriptors) const
{
    uint32_t descriptorCount = static_cast<uint32_t>(descriptors.size());
    Core::Write(out, descriptorCount);

    for (const RawDescriptorSet& descriptor : descriptors)
    {
        Core::Write(out, descriptor.index);

        uint32_t nameLen = static_cast<uint32_t>(descriptor.name.size());
        Core::Write(out, nameLen);
        if (nameLen > 0)
            out.write(descriptor.name.data(), nameLen);

        uint32_t bindingCount = static_cast<uint32_t>(descriptor.bindings.size());
        Core::Write(out, bindingCount);

        for (const RawDescriptorSetBinding& binding : descriptor.bindings)
        {
            Core::Write(out, binding.index);

            uint32_t bindingNameLen = static_cast<uint32_t>(binding.name.size());
            Core::Write(out, bindingNameLen);
            if (bindingNameLen > 0)
                out.write(binding.name.data(), bindingNameLen);

            Core::Write(out, binding.type);
            Core::Write(out, binding.dataSize);
            Core::Write(out, binding.stage);
            Core::Write(out, binding.count);
            Core::Write(out, binding.isBindlessArray);
            WriteVariableAttributes(out, binding.rawAttributes);
        }

        WriteVariableAttributes(out, descriptor.rawAttributes);
    }
}

void ShaderCompiler::WritePushConstants(std::ofstream& out, const std::vector<RawPushConstant>& pushConstants) const
{
    uint32_t pushConstantCount = static_cast<uint32_t>(pushConstants.size());
    Core::Write(out, pushConstantCount);

    for (const RawPushConstant& pushConstant : pushConstants)
    {
        uint32_t nameLen = static_cast<uint32_t>(pushConstant.name.size());
        Core::Write(out, nameLen);
        if (nameLen > 0)
            out.write(pushConstant.name.data(), nameLen);

        Core::Write(out, pushConstant.size);
        Core::Write(out, pushConstant.offset);
        Core::Write(out, pushConstant.stage);

        uint32_t bindingsCount = static_cast<uint32_t>(pushConstant.bindings.size());
        Core::Write(out, bindingsCount);

        for (const RawPushConstantBinding& binding : pushConstant.bindings)
        {
            uint32_t bindingNameLen = static_cast<uint32_t>(binding.name.size());
            Core::Write(out, bindingNameLen);
            if (bindingNameLen > 0)
                out.write(binding.name.data(), bindingNameLen);

            Core::Write(out, binding.type);
            Core::Write(out, binding.size);
            Core::Write(out, binding.offset);
            WriteVariableAttributes(out, binding.rawAttributes);
        }

        WriteVariableAttributes(out, pushConstant.rawAttributes);
    }
}

void ShaderCompiler::WriteVertexAttributes(std::ofstream& out, const std::vector<VertexAttributeLayout>& vertexAttributeLayouts) const
{
    uint32_t attributesCount = static_cast<uint32_t>(vertexAttributeLayouts.size());
    Core::Write(out, attributesCount);

    for (const VertexAttributeLayout& attribute : vertexAttributeLayouts)
    {
        Core::Write(out, attribute.location);
        Core::Write(out, attribute.binding);
        Core::Write(out, attribute.offset);
        Core::Write(out, attribute.format);
        size_t nameLen = attribute.name.size();
        Core::Write(out, nameLen);
        for (size_t i = 0; i < nameLen; ++i)
        {
            Core::Write(out, attribute.name[i]);
        }
    }
}

void ShaderCompiler::WriteVertexBindings(std::ofstream& out, const std::vector<VertexBindingLayout>& vertexBindingLayouts) const
{
    uint32_t bindingsCount = static_cast<uint32_t>(vertexBindingLayouts.size());
    Core::Write(out, bindingsCount);

    for (const VertexBindingLayout& binding : vertexBindingLayouts)
    {
        Core::Write(out, binding.binding);
        Core::Write(out, binding.stride);
        Core::Write(out, binding.inputRate);
    }
}

void ShaderCompiler::ReadReflectionData(std::ifstream& in, ShaderData& bin, bool isGlobalLayout, bool usesGlobalLayout) const
{
    bin.rawAttributes = ReadRawAttributes(in);
    bin.vertexAttributes = ReadVertexAttributes(in);
    bin.vertexBindings = ReadVertexBindings(in);

    if (!isGlobalLayout && usesGlobalLayout)
        return;

    bin.descriptors = ReadDescriptors(in);
    bin.pushConstants = ReadPushConstants(in);
}

std::vector<RawAttribute> ShaderCompiler::ReadRawAttributes(std::ifstream &in) const
{
    std::vector<RawAttribute> attributes{};

    uint32_t attributesCount = 0;
    Core::Read(in, attributesCount);
    attributes.resize(attributesCount);

    for (uint32_t i = 0; i < attributesCount; ++i)
    {
        Core::Read(in, attributes[i].nameHash);
        Core::Read(in, attributes[i].argCount);

        for (uint8_t j = 0; j < attributes[i].argCount; ++j)
        {
            AttributeArg& arg = attributes[i].args[j];
            uint8_t type;
            Core::Read(in, type);
            arg.type = static_cast<AttributeArg::Type>(type);

            switch (arg.type)
            {
                case AttributeArg::Type::Bool:       Core::Read(in, arg.b); break;
                case AttributeArg::Type::Int:        Core::Read(in, arg.i); break;
                case AttributeArg::Type::Float:      Core::Read(in, arg.f); break;
                case AttributeArg::Type::StringHash: Core::Read(in, arg.stringHash); break;
                default: break;
            }
        }
    }

    return attributes;
}

std::vector<RawDescriptorSet> ShaderCompiler::ReadDescriptors(std::ifstream& in) const
{
    std::vector<RawDescriptorSet> descriptors{};
    uint32_t descriptorCount = 0;

    Core::Read(in, descriptorCount);
    descriptors.resize(descriptorCount);

    for (uint32_t i = 0; i < descriptorCount; ++i)
    {
        RawDescriptorSet& descriptor = descriptors[i];
        Core::Read(in, descriptor.index);

        uint32_t nameLen = 0;
        Core::Read(in, nameLen);
        descriptor.name.resize(nameLen);
        if (nameLen > 0)
            in.read(descriptor.name.data(), nameLen);

        uint32_t bindingCount = 0;
        Core::Read(in, bindingCount);
        descriptor.bindings.resize(bindingCount);

        for (uint32_t j = 0; j < bindingCount; ++j)
        {
            RawDescriptorSetBinding& binding = descriptor.bindings[j];
            Core::Read(in, binding.index);

            uint32_t bindingNameLen = 0;
            Core::Read(in, bindingNameLen);
            binding.name.resize(bindingNameLen);
            if (bindingNameLen > 0)
                in.read(binding.name.data(), bindingNameLen);

            Core::Read(in, binding.type);
            Core::Read(in, binding.dataSize);
            Core::Read(in, binding.stage);
            Core::Read(in, binding.count);
            Core::Read(in, binding.isBindlessArray);
            binding.rawAttributes = ReadRawAttributes(in);
        }

        descriptor.rawAttributes = ReadRawAttributes(in);
    }

    return descriptors;
}

std::vector<RawPushConstant> ShaderCompiler::ReadPushConstants(std::ifstream& in) const
{
    uint32_t pushConstantCount = 0;
    Core::Read(in, pushConstantCount);

    std::vector<RawPushConstant> pushConstants(pushConstantCount);
    for (uint32_t i = 0; i < pushConstantCount; ++i)
    {
        RawPushConstant& pushConstant = pushConstants[i];

        uint32_t nameLen = 0;
        Core::Read(in, nameLen);
        pushConstant.name.resize(nameLen);
        if (nameLen > 0)
            in.read(pushConstant.name.data(), nameLen);

        Core::Read(in, pushConstant.size);
        Core::Read(in, pushConstant.offset);
        Core::Read(in, pushConstant.stage);

        uint32_t bindingsCount = 0;
        Core::Read(in, bindingsCount);
        pushConstant.bindings.resize(bindingsCount);

        for (uint32_t j = 0; j < bindingsCount; ++j)
        {
            RawPushConstantBinding& binding = pushConstant.bindings[j];

            uint32_t bindingNameLen = 0;
            Core::Read(in, bindingNameLen);
            binding.name.resize(bindingNameLen);
            if (bindingNameLen > 0)
                in.read(binding.name.data(), bindingNameLen);

            Core::Read(in, binding.type);
            Core::Read(in, binding.size);
            Core::Read(in, binding.offset);
            binding.rawAttributes = ReadRawAttributes(in);
        }

        pushConstant.rawAttributes = ReadRawAttributes(in);
    }

    return pushConstants;
}

std::vector<VertexAttributeLayout> ShaderCompiler::ReadVertexAttributes(std::ifstream& in) const
{
    std::vector<VertexAttributeLayout> attributes{};
    uint32_t attributesCount;

    Core::Read(in, attributesCount);

    attributes.resize(attributesCount);
    for (uint32_t i = 0; i < attributesCount; ++i)
    {
        Core::Read(in, attributes[i].location);
        Core::Read(in, attributes[i].binding);
        Core::Read(in, attributes[i].offset);
        Core::Read(in, attributes[i].format);
        size_t nameLen;
        Core::Read(in, nameLen);
        for (size_t k = 0; k < nameLen; ++k)
        {
            char nameChar;
            Core::Read(in, nameChar);
            attributes[i].name += nameChar;
        }
    }

    return attributes;
}

std::vector<VertexBindingLayout> ShaderCompiler::ReadVertexBindings(std::ifstream& in) const
{
    std::vector<VertexBindingLayout> bindings{};
    uint32_t bindingsCount;

    Core::Read(in, bindingsCount);

    bindings.resize(bindingsCount);
    for (uint32_t i = 0; i < bindingsCount; ++i)
    {
        Core::Read(in, bindings[i].binding);
        Core::Read(in, bindings[i].stride);
        Core::Read(in, bindings[i].inputRate);
    }

    return bindings;
}

END_NAMESPACE_CORE