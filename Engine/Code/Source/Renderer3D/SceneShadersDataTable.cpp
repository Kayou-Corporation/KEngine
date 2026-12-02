#include "SceneShadersDataTable.hpp"

#include "KEngine.hpp"

BEGIN_NAMESPACE_3DRENDERER
    SceneShadersDataTable::SceneShadersDataTable()
{
    m_shaderEntries.reserve(50);
    m_currentID = 0;
}

void SceneShadersDataTable::AddShaderEntry(const ShaderEntry& entry, bool instantLoad)
{
    m_shaderEntries.push_back(entry);
    m_shaderNameToPos[entry.shaderName] = m_shaderEntries.size() - 1;

    m_shaderBindingData.push_back(ShaderBindingData());

    if (instantLoad)
    {
        LoadShaderBindingData(entry);
    }

}

void SceneShadersDataTable::RemoveAllShaderEntries()
{
    m_shaderEntries.clear();
    m_shaderNameToPos.clear();
    m_currentID = 0;
}

ShaderBindingData SceneShadersDataTable::GetShaderBindingData(const std::string &shaderName)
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

uint32_t SceneShadersDataTable::GetNextShaderID()
{
    m_currentID++;
    return m_currentID--;
}

void SceneShadersDataTable::LoadShaderBindingData(const ShaderEntry &entry)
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
        Core::PushConstantLayoutHandle pushConstantLayouts = device->CreatePushConstantLayout(shader);
        data.pushConstantLayouts = pushConstantLayouts;
        if (data.pushConstantLayouts->GetSize() == 0)
        {
            data.emptyConstants = true;
        }

        data.hasBeenLoaded = true;
    }
}

END_NAMESPACE_3DRENDERER
