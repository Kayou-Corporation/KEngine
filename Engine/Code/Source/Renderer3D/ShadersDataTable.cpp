#include "ShadersDataTable.hpp"

#include "KEngine.hpp"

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

END_NAMESPACE_3DRENDERER
