#pragma once

#include <string>

#include "Renderer3DModule.hpp"
#include "RHI/API/RHI.hpp"
#include "RHI/API/PipelineCommon.hpp"

BEGIN_NAMESPACE_3DRENDERER

struct ShaderEntry
{
	std::string shaderName;
	Core::ShaderStage shaderStage;
	bool useGlobalLayout;
	bool isGlobalLayout;
};

struct ShaderBindingData
{
	ShaderBindingData() = default;
	~ShaderBindingData() = default;

	std::vector<Core::DescriptorSetLayoutHandle> descriptorSetLayouts;
	Core::PushConstantLayoutHandle pushConstantLayouts;

	bool emptyLayouts;
	bool emptyConstants;
	bool hasBeenLoaded = false;
};

class SceneShadersDataTable
{
public:
	SceneShadersDataTable();
	~SceneShadersDataTable() = default;

	void AddShaderEntry(const ShaderEntry& entry, bool instantLoad);
	void RemoveAllShaderEntries();

	ShaderBindingData GetShaderBindingData(const std::string& shaderName);

private:
	uint32_t GetNextShaderID();
	void LoadShaderBindingData(const ShaderEntry& entry);


	std::vector<ShaderEntry> m_shaderEntries;
	std::vector<ShaderBindingData> m_shaderBindingData;
	std::unordered_map<std::string, uint32_t> m_shaderNameToPos;

	uint32_t m_currentID = 0;
};

END_NAMESPACE_3DRENDERER