#pragma once

#include <string>

#include "Renderer3DModule.hpp"
#include "RHI/API/RHI.hpp"
#include "RHI/API/PipelineCommon.hpp"
#include "RHI/API/PushConstant.hpp"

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
	std::vector<Core::PushConstantLayoutHandle> pushConstantLayouts;

	bool emptyLayouts;
	bool emptyConstants;
	bool hasBeenLoaded = false;
};

class ShadersDataTable
{
public:
	ShadersDataTable();
	~ShadersDataTable() = default;

	void AddShaderEntry(const ShaderEntry& entry, bool instantLoad);
	void RemoveAllShaderEntries();

	ShaderBindingData GetShaderBindingData(const std::string& shaderName);
	//Core::DescriptorSetLayoutHandle GetMatchingLayout(const std::string& shaderName, Core::DescriptorSetHandle descriptorSet);
	//Core::PushConstantLayoutHandle GetMatchingLayout(const std::string& shaderName, Core::PushConstantHandle pushConstant);

private:
	uint32_t GetNextShaderID();
	void LoadShaderBindingData(const ShaderEntry& entry);
	bool IsEqual(Core::RawDescriptorSetBinding bindingA, Core::RawDescriptorSetBinding bindingB);
	bool IsEqual(Core::RawPushConstantBinding bindingA, Core::RawPushConstantBinding bindingB);


	std::vector<ShaderEntry> m_shaderEntries;
	std::vector<ShaderBindingData> m_shaderBindingData;
	std::unordered_map<std::string, uint32_t> m_shaderNameToPos;

	uint32_t m_currentID = 0;
};

END_NAMESPACE_3DRENDERER