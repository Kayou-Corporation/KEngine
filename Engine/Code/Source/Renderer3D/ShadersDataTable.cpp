#include "ShadersDataTable.hpp"

#include "KEngine.hpp"
#include "RHI/API/PushConstant.hpp"

BEGIN_NAMESPACE_3DRENDERER
    ShadersDataTable::ShadersDataTable()
{
    m_shaderEntries.reserve(50);
    m_currentID = 0;
}

void ShadersDataTable::AddShaderEntry(const ShaderEntry& entry, bool instantLoad)
{
    m_shaderEntries.push_back(entry);
    m_shaderNameToPos[entry.shaderName] = m_shaderEntries.size() - 1;

    m_shaderBindingData.push_back(ShaderBindingData());

    if (instantLoad)
    {
        LoadShaderBindingData(entry);
    }

}

void ShadersDataTable::RemoveAllShaderEntries()
{
    m_shaderEntries.clear();
    m_shaderNameToPos.clear();
    m_currentID = 0;
}

ShaderBindingData ShadersDataTable::GetShaderBindingData(const std::string &shaderName)
{
    if (m_shaderNameToPos.find(shaderName) == m_shaderNameToPos.end())
    {
        spdlog::error("ShaderDataTable::GetShaderBindingData : Shader not found: {}", shaderName);
        return ShaderBindingData();
    }

    uint32_t index = m_shaderNameToPos.at(shaderName);
    if (index >= m_shaderBindingData.size())
    {
        spdlog::error("ShaderDataTable::GetShaderBindingData : Shader binding data not found for shader: {}", shaderName);
        return ShaderBindingData();
    }

    ShaderBindingData& data = m_shaderBindingData[index];

    if (data.hasBeenLoaded)
    {
        bool globalDebug = false;
        if (data.emptyLayouts && data.emptyConstants)
        {
            spdlog::error("ShaderDataTable::GetShaderBindingData : Shader binding data is empty for shader: {}", shaderName);
            globalDebug = true;
        }

        if (data.emptyLayouts && !globalDebug)
        {
            spdlog::warn("ShaderDataTable::GetShaderBindingData : Shader descriptor set layouts are empty for shader: {}", shaderName);
        }

        if (data.emptyConstants && !globalDebug)
        {
            spdlog::warn("ShaderDataTable::GetShaderBindingData : Shader push constant layouts are empty for shader: {}", shaderName);
        }
    }
    else
    {
        LoadShaderBindingData(m_shaderEntries[index]);
    }

    return data;
}

//Core::DescriptorSetLayoutHandle ShadersDataTable::GetMatchingLayout(const std::string &shaderName, Core::DescriptorSetHandle descriptorSet)
//{
//    const std::vector<Core::Binding>& descriptorBindings = descriptorSet->GetBindings();
//
//    auto it = m_shaderNameToPos.find(shaderName);
//    if (it == m_shaderNameToPos.end())
//    {
//        return Core::DescriptorSetLayoutHandle{};
//    }
//
//    const ShaderBindingData& data = m_shaderBindingData[it->second];
//
//    for (const Core::DescriptorSetLayoutHandle& layout : data.descriptorSetLayouts)
//    {
//        const std::vector<Core::Binding>& layoutBindings = layout->GetShaderBindings();
//
//        if (layoutBindings.size() != descriptorBindings.size())
//        {
//            continue;
//        }
//
//        bool isMatch = true;
//        for (size_t i = 0; i < layoutBindings.size(); ++i)
//        {
//            if (!IsEqual(layoutBindings[i], descriptorBindings[i]))
//            {
//                isMatch = false;
//                break;
//            }
//        }
//
//        if (isMatch)
//        {
//            return layout;
//        }
//    }
//
//    return Core::DescriptorSetLayoutHandle{};
//}
//
//Core::PushConstantLayoutHandle ShadersDataTable::GetMatchingLayout(const std::string &shaderName, Core::PushConstantHandle pushConstant)
//{
//    auto it = m_shaderNameToPos.find(shaderName);
//    if (it == m_shaderNameToPos.end())
//    {
//        return Core::PushConstantLayoutHandle{};
//    }
//
//    const ShaderBindingData& data = m_shaderBindingData[it->second];
//    const auto& pcRanges = pushConstant->GetAllConstants();
//
//    for (const Core::PushConstantLayoutHandle& layout : data.pushConstantLayouts)
//    {
//        const auto& layoutRanges = layout->GetBindings();
//
//        if (layoutRanges.size() != pcRanges.size())
//        {
//            continue;
//        }
//
//        bool isMatch = true;
//        for (size_t i = 0; i < layoutRanges.size(); ++i)
//        {
//            if (!IsEqual(layoutRanges[i], pcRanges[i]))
//            {
//                isMatch = false;
//                break;
//            }
//        }
//
//        if (isMatch)
//        {
//            return layout;
//        }
//    }
//
//    return Core::PushConstantLayoutHandle{};
//}

uint32_t ShadersDataTable::GetNextShaderID()
{
    m_currentID++;
    return m_currentID--;
}

void ShadersDataTable::LoadShaderBindingData(const ShaderEntry &entry)
{
    Core::DeviceHandle device = Core::KEngine::Get().GetDevice();

    Core::ShaderHandle shader = device->CreateShader(entry.shaderName, entry.shaderStage, entry.isGlobalLayout, entry.useGlobalLayout);

    ShaderBindingData& data = m_shaderBindingData[m_shaderNameToPos[entry.shaderName]];
    data.hasBeenLoaded = true;

    if (shader)
    {
        std::vector<Core::DescriptorSetLayoutHandle> descriptorSetLayouts = device->CreateDescriptorSetsLayouts(shader);
        data.descriptorSetLayouts = descriptorSetLayouts;
        if (data.descriptorSetLayouts.empty())
        {
            data.emptyLayouts = true;
        }
        std::vector<Core::PushConstantLayoutHandle> pushConstantLayouts = device->CreatePushConstantLayouts(shader);
        data.pushConstantLayouts = pushConstantLayouts;
        if (data.pushConstantLayouts.empty())
        {
            data.emptyConstants = true;
        }

        data.hasBeenLoaded = true;
    }
}

bool ShadersDataTable::IsEqual(Core::RawDescriptorSetBinding bindingA, Core::RawDescriptorSetBinding bindingB)
{
    if (bindingA.index != bindingB.index)
        return false;
    if (bindingA.name != bindingB.name)
        return false;
    if (bindingA.type != bindingB.type)
        return false;
    if (bindingA.dataSize != bindingB.dataSize)
        return false;
    if (bindingA.stage != bindingB.stage)
        return false;
    if (bindingA.count != bindingB.count)
        return false;
    if (bindingA.isBindlessArray != bindingB.isBindlessArray)
        return false;
    if (bindingA.rawAttributes.size() != bindingB.rawAttributes.size())
        return false;

    for (size_t i = 0; i < bindingA.rawAttributes.size(); ++i)
    {
        if (bindingA.rawAttributes[i].nameHash != bindingB.rawAttributes[i].nameHash)
            return false;
        if (bindingA.rawAttributes[i].argCount != bindingB.rawAttributes[i].argCount)
            return false;
        for (size_t j = 0; j < bindingA.rawAttributes[i].argCount; ++j)
        {
            if (bindingA.rawAttributes[i].args[j].type != bindingB.rawAttributes[i].args[j].type)
                return false;

            switch (bindingA.rawAttributes[i].args[j].type)
            {
                case Core::AttributeArg::Type::Bool:
                    if (bindingA.rawAttributes[i].args[j].b != bindingB.rawAttributes[i].args[j].b)
                        return false;
                    break;
                case Core::AttributeArg::Type::Int:
                    if (bindingA.rawAttributes[i].args[j].i != bindingB.rawAttributes[i].args[j].i)
                        return false;
                    break;
                case Core::AttributeArg::Type::Float:
                    if (bindingA.rawAttributes[i].args[j].f != bindingB.rawAttributes[i].args[j].f)
                        return false;
                    break;
                case Core::AttributeArg::Type::StringHash:
                    if (bindingA.rawAttributes[i].args[j].stringHash != bindingB.rawAttributes[i].args[j].stringHash)
                        return false;
                    break;
                default:
                    break;
            }
        }
    }

    return true;
}

bool ShadersDataTable::IsEqual(Core::RawPushConstantBinding bindingA, Core::RawPushConstantBinding bindingB)
{
    if (bindingA.name != bindingB.name)
        return false;
    if (bindingA.type != bindingB.type)
        return false;
    if (bindingA.size != bindingB.size)
        return false;
    if (bindingA.offset != bindingB.offset)
        return false;

    if (bindingA.rawAttributes.size() != bindingB.rawAttributes.size())
        return false;

    for (size_t i = 0; i < bindingA.rawAttributes.size(); ++i)
    {
        if (bindingA.rawAttributes[i].nameHash != bindingB.rawAttributes[i].nameHash)
            return false;
        if (bindingA.rawAttributes[i].argCount != bindingB.rawAttributes[i].argCount)
            return false;
        for (size_t j = 0; j < bindingA.rawAttributes[i].argCount; ++j)
        {
            if (bindingA.rawAttributes[i].args[j].type != bindingB.rawAttributes[i].args[j].type)
                return false;

            switch (bindingA.rawAttributes[i].args[j].type)
            {
                case Core::AttributeArg::Type::Bool:
                    if (bindingA.rawAttributes[i].args[j].b != bindingB.rawAttributes[i].args[j].b)
                        return false;
                    break;
                case Core::AttributeArg::Type::Int:
                    if (bindingA.rawAttributes[i].args[j].i != bindingB.rawAttributes[i].args[j].i)
                        return false;
                    break;
                case Core::AttributeArg::Type::Float:
                    if (bindingA.rawAttributes[i].args[j].f != bindingB.rawAttributes[i].args[j].f)
                        return false;
                    break;
                case Core::AttributeArg::Type::StringHash:
                    if (bindingA.rawAttributes[i].args[j].stringHash != bindingB.rawAttributes[i].args[j].stringHash)
                        return false;
                    break;
                default:
                    break;
            }
        }
    }

    return true;
}

END_NAMESPACE_3DRENDERER
