#pragma once

#include "Core/RHI/API/RHI.hpp"
#include "ShaderResources.hpp"
#include "Utils/File.hpp"

BEGIN_NAMESPACE_CORE
    // Common functions for shader reflection and compilation
std::string GetShaderName(const std::string& path);

inline std::string CacheShaderPath(const std::string& hash, const std::string& name, const char* ext)
{
	return "Cache/Shaders/" + name + '.' + hash + ext;
}

std::string HashFile(const std::string& content, const std::string& entry);

struct ShaderData
{
    std::vector<uint8_t> spirv{};

#if defined(KWINDOWS)
    std::vector<uint8_t> dxil{};
#endif

	std::vector<RawAttribute> rawAttributes{};

    std::vector<RawDescriptorSet> descriptors{};

    std::vector<RawPushConstant> pushConstants{};

    std::vector<VertexAttributeLayout> vertexAttributes{};

    std::vector<VertexBindingLayout> vertexBindings{};
};

class ShaderCompiler
{
public:
    void Initialize(const std::string& mainShadersDir, const std::string& customShadersDir = "", bool recursiveSearch = false);
    ShaderData Load(const std::string& file, const ShaderStage& stage, bool isGlobalLayout, bool usesGlobalLayout, RendererAPI rendererAPI) const;

private:
    ShaderData Compile(const std::string& file, const std::string& content, const std::string& entry, const ShaderStage& stage, bool isGlobalLayout, bool usesGlobalLayout) const;
    ShaderData Reflect(ShaderData& bin, slang::ProgramLayout* layout, const ShaderStage& stage, bool isGlobalLayout, bool usesGlobalLayout) const;
    static std::vector<VertexAttributeLayout> ReflectVertexInputs(slang::ProgramLayout* layout);
    std::vector<RawAttribute> GetShaderAttributes(slang::ProgramLayout* layout) const;
    std::vector<RawAttribute> GetVariableAttributes(slang::VariableLayoutReflection* field) const;


    static inline ShaderDataType GetFormatFromSlangType(slang::TypeLayoutReflection* typeLayout);
    static inline ShaderDataType GetFormatFromSlangType(slang::VariableLayoutReflection* subField);
    static inline uint32_t GetFormatSize(ShaderDataType format);
    static inline uint32_t GetDataSize(slang::TypeLayoutReflection* typeLayout);

	void WriteReflectionData(std::ofstream& out, const ShaderData& bin, bool isGlobalLayout, bool usesGlobalLayout) const;
    void WriteReflectionDataSize(std::ofstream& out, const ShaderData& bin) const;
    size_t WriteReflectionAttributesSize(const std::vector<RawAttribute>& attributes) const;
    void WriteShaderAttributes(std::ofstream& out, const ShaderData& bin) const;
    void WriteVariableAttributes(std::ofstream& out, const std::vector<RawAttribute>& attributes) const;
	void WriteDescriptors(std::ofstream& out, const std::vector<RawDescriptorSet>& descriptors) const;
	void WritePushConstants(std::ofstream& out, const std::vector<RawPushConstant>& pushConstants) const;
	void WriteVertexAttributes(std::ofstream& out, const std::vector<VertexAttributeLayout>& vertexAttributeLayouts) const;
	void WriteVertexBindings(std::ofstream& out, const std::vector<VertexBindingLayout>& vertexBindingLayouts) const;

	void ReadReflectionData(std::ifstream& in, ShaderData& bin, bool isGlobalLayout, bool usesGlobalLayout) const;
    std::vector<RawAttribute> ReadRawAttributes(std::ifstream& in) const;
	std::vector<RawDescriptorSet> ReadDescriptors(std::ifstream& in) const;
	std::vector<RawPushConstant> ReadPushConstants(std::ifstream& in) const;
	std::vector<VertexAttributeLayout> ReadVertexAttributes(std::ifstream& in) const;
	std::vector<VertexBindingLayout> ReadVertexBindings(std::ifstream& in) const;

    template <typename T>
    bool CheckIsFileOpenOrValid(T& file, const std::string& name) const;

    Slang::ComPtr<slang::IGlobalSession> m_globalSession;
    Slang::ComPtr<slang::ISession> m_session;
};

inline ShaderDataType ShaderCompiler::GetFormatFromSlangType(slang::TypeLayoutReflection* typeLayout)
{
    if (!typeLayout)
        return ShaderDataType::Float32_1;

    auto kind = typeLayout->getKind();
    auto scalarType = typeLayout->getScalarType();

    uint32_t elementCount = 1;
    if (kind == slang::TypeReflection::Kind::Vector)
    {
        elementCount = static_cast<uint32_t>(typeLayout->getElementCount());
    }

    if (scalarType == slang::TypeReflection::ScalarType::Float32)
    {
        switch (elementCount)
        {
        case 1: return ShaderDataType::Float32_1;
        case 2: return ShaderDataType::Float32_2;
        case 3: return ShaderDataType::Float32_3;
        case 4: return ShaderDataType::Float32_4;
        default: return ShaderDataType::Float32_1;
        }
    }
    else if (scalarType == slang::TypeReflection::ScalarType::Int32)
    {
        switch (elementCount)
        {
        case 1: return ShaderDataType::Int32_1;
        case 2: return ShaderDataType::Int32_2;
        case 3: return ShaderDataType::Int32_3;
        case 4: return ShaderDataType::Int32_4;
        default: return ShaderDataType::Int32_1;
        }
    }
    else if (scalarType == slang::TypeReflection::ScalarType::UInt32)
    {
        switch (elementCount)
        {
        case 1: return ShaderDataType::Uint32_1;
        case 2: return ShaderDataType::Uint32_2;
        case 3: return ShaderDataType::Uint32_3;
        case 4: return ShaderDataType::Uint32_4;
        default: return ShaderDataType::Uint32_1;
        }
    }
    return ShaderDataType::Float32_1;
}

inline ShaderDataType ShaderCompiler::GetFormatFromSlangType(slang::VariableLayoutReflection* subField)
{
    if (!subField)
        return ShaderDataType::Float32_1;

    slang::TypeLayoutReflection* typeLayout = subField->getTypeLayout();
    if (!typeLayout)
        return ShaderDataType::Float32_1;

    auto kind = typeLayout->getKind();
    auto scalarType = typeLayout->getScalarType();

    uint32_t elementCount = 1;
    if (kind == slang::TypeReflection::Kind::Vector)
    {
        elementCount = static_cast<uint32_t>(typeLayout->getElementCount());
    }

    if (scalarType == slang::TypeReflection::ScalarType::Float32)
    {
        switch (elementCount)
        {
        case 1: return ShaderDataType::Float32_1;
        case 2: return ShaderDataType::Float32_2;
        case 3: return ShaderDataType::Float32_3;
        case 4: return ShaderDataType::Float32_4;
        default: return ShaderDataType::Float32_1;
        }
    }
    else if (scalarType == slang::TypeReflection::ScalarType::Int32)
    {
        switch (elementCount)
        {
        case 1: return ShaderDataType::Int32_1;
        case 2: return ShaderDataType::Int32_2;
        case 3: return ShaderDataType::Int32_3;
        case 4: return ShaderDataType::Int32_4;
        default: return ShaderDataType::Int32_1;
        }
    }
    else if (scalarType == slang::TypeReflection::ScalarType::UInt32)
    {
        switch (elementCount)
        {
        case 1: return ShaderDataType::Uint32_1;
        case 2: return ShaderDataType::Uint32_2;
        case 3: return ShaderDataType::Uint32_3;
        case 4: return ShaderDataType::Uint32_4;
        default: return ShaderDataType::Uint32_1;
        }
    }
    else if (scalarType == slang::TypeReflection::ScalarType::Bool)
    {
        return ShaderDataType::Bool_1;
    }

    return ShaderDataType::Float32_1;
}

inline uint32_t ShaderCompiler::GetFormatSize(ShaderDataType type)
{
    switch (type)
    {
    case ShaderDataType::Float32_1:
    case ShaderDataType::Int32_1:
    case ShaderDataType::Uint32_1:
        return 4;
    case ShaderDataType::Float32_2:
    case ShaderDataType::Int32_2:
    case ShaderDataType::Uint32_2:
        return 8;
    case ShaderDataType::Float32_3:
    case ShaderDataType::Int32_3:
    case ShaderDataType::Uint32_3:
        return 12;
    case ShaderDataType::Float32_4:
    case ShaderDataType::Int32_4:
    case ShaderDataType::Uint32_4:
        return 16;
    default:
        return 0;
    }
}

inline uint32_t ShaderCompiler::GetDataSize(slang::TypeLayoutReflection* typeLayout)
{
    if (!typeLayout)
        return 0;

    if (typeLayout->getKind() == slang::TypeReflection::Kind::Array)
    {
        typeLayout = typeLayout->getElementTypeLayout();
        if (!typeLayout)
            return 0;
    }

    const auto kind = typeLayout->getKind();

    if (kind == slang::TypeReflection::Kind::ConstantBuffer ||
        kind == slang::TypeReflection::Kind::ParameterBlock ||
        kind == slang::TypeReflection::Kind::Resource)
    {
        slang::TypeLayoutReflection* elementLayout = typeLayout->getElementTypeLayout();
        if (!elementLayout)
            return 0;

        size_t size = elementLayout->getSize(SLANG_PARAMETER_CATEGORY_UNIFORM);
        if (size == 0)
        {
            size = elementLayout->getStride();
        }
        if (size == 0)
        {
            size = elementLayout->getSize();
        }
        return size;
    }

    size_t size = typeLayout->getSize(SLANG_PARAMETER_CATEGORY_UNIFORM);
    return (size != 0) ? size : typeLayout->getSize();
}

template <typename T>
bool ShaderCompiler::CheckIsFileOpenOrValid(T& file, const std::string& name) const
{
    static_assert((std::is_base_of<std::ifstream, T>::value || std::is_base_of<std::ofstream, T>::value || std::is_base_of<std::fstream, T>::value), "File object is not of right type. Right types are: std::ifstream, std::ofstream and std::fstream");

    if (Core::IsFileOpenOrValid<T>(file))
        return true;

    spdlog::error("Failed to open shader file: {}", name);
    return false;
}



END_NAMESPACE_CORE