#pragma once

#include "RHI.hpp"
#include "RHI/API/Shader.hpp"
#include <string>
#include <vector>

BEGIN_NAMESPACE_CORE

class DescriptorSetLayout
{
public:
	virtual ~DescriptorSetLayout() = default;

	KAPI std::string GetName() const { return m_descriptorName; }
	KAPI uint32_t GetIndex() const { return m_descriptorIndex; }
	KAPI bool GetHasBoundless() const { return m_hasBoundless; }

	KAPI const std::vector<RawDescriptorSetBinding>& GetBindings() const { return m_bindings; }
	KAPI const std::vector<std::string> GetBindingsNames() const;
	KAPI const std::unordered_map<Core::DescriptorType, uint32_t> GetBindingsRange() const;

	KAPI const std::vector<RawAttribute>& GetAttributes() const { return m_attributes; }

protected:
	std::string m_descriptorName;
	uint32_t m_descriptorIndex;
	bool m_hasBoundless = false;

	std::vector<RawDescriptorSetBinding> m_bindings;
	std::vector<RawAttribute> m_attributes;
};


class PushConstantLayout
{
public:
	virtual ~PushConstantLayout() = default;

	KAPI std::string GetName() const { return m_name; }
	KAPI uint32_t GetSize() const { return m_size; }
	KAPI uint32_t GetOffset() const { return m_offset; }
	KAPI ShaderStage GetStage() const { return m_stage; }

	KAPI const std::vector<RawPushConstantBinding>& GetConstants() const { return m_constants; }
	KAPI const std::vector<RawAttribute>& GetAttributes() const { return m_attributes; }

protected:
	std::string  m_name;
	uint32_t m_size;
	uint32_t m_offset;
	ShaderStage m_stage;

	std::vector<RawPushConstantBinding> m_constants;
	std::vector<RawAttribute> m_attributes;
};

class PipelineLayout
{
public:
	virtual ~PipelineLayout() = default;

	KAPI DescriptorSetLayoutHandle GetDescriptorSetLayout(std::string name) const;
	KAPI DescriptorSetLayoutHandle GetDescriptorSetLayout(uint32_t index) const;
	KAPI std::vector<DescriptorSetLayoutHandle>& GetAllDescriptorSetsLayouts() { return m_descriptorsLayouts; }
	KAPI std::vector<std::string> GetAllDescriptorSetsLayoutsNames()const;
	KAPI uint32_t GetDescriptorSetLayoutIndex(std::string name) const;

	KAPI PushConstantLayoutHandle GetPushConstantLayouts(std::string name) const;
	KAPI std::vector<PushConstantLayoutHandle>& GetAllPushConstantsLayouts() { return m_pushConstantsLayouts; }

	KAPI void AddDescriptorSetLayout(DescriptorSetLayoutHandle layout) { m_descriptorsLayouts.push_back(layout); }
	KAPI void AddPushConstantLayout(PushConstantLayoutHandle layout) { m_pushConstantsLayouts.push_back(layout); }

protected:
	std::vector<DescriptorSetLayoutHandle> m_descriptorsLayouts;
	std::vector<PushConstantLayoutHandle> m_pushConstantsLayouts;
};

class Pipeline
{
public:
	virtual ~Pipeline() = default;

	KAPI PipelineType GetType() { return m_type; }
	KAPI PipelineLayoutHandle GetLayout() { return m_layout; }

	KAPI void SetType(PipelineType type) { m_type = type; }
	KAPI void SetLayout(PipelineLayoutHandle layout) { m_layout = layout; }


protected:
	PipelineType m_type;
	PipelineLayoutHandle m_layout;
};



END_NAMESPACE_CORE