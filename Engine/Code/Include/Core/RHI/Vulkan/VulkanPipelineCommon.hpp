#pragma once

#include "RHI/API/PipelineCommon.hpp"

#include "RHI/Vulkan/VulkanUtils.hpp"

BEGIN_NAMESPACE_CORE

struct VulkanBinding
{
	VulkanBinding() = default;
	~VulkanBinding() = default;

	std::string name;
	vk::DescriptorSetLayoutBinding binding;
	bool boundless = false;
};

class VulkanDescriptorSetLayout : public DescriptorSetLayout
{
public:
	VulkanDescriptorSetLayout() = default;
	virtual ~VulkanDescriptorSetLayout() override = default;

public:
	vk::DescriptorSetLayout GetHandle() { return m_descriptorSetLayout; }
	VulkanBinding GetVulkanBinding(std::string name);
	VulkanBinding GetVulkanBinding(uint32_t bindingIndex);
	std::vector<VulkanBinding> GetVulkanBindings() { return m_vulkanBindings; }
	std::vector<vk::DescriptorSetLayoutBinding>& GetAllVulkanBindings();

// RHI Setter
public:
	void SetRHIName(std::string name) { m_descriptorName = name; }
	void SetRHIIndex(uint32_t index) { m_descriptorIndex = index; }
	void SetRHIHasBoundless(bool array) { m_hasBoundless = array; }
	void SetRHIBindings(const std::vector<RawDescriptorSetBinding>& bindings) { m_bindings = bindings; }
	void SetRHIAttributes(const std::vector<RawAttribute>& attributes) { m_attributes = attributes; }

// Vulkan Setter
public:
	void SetVulkanHandle(vk::DescriptorSetLayout layout) { m_descriptorSetLayout = layout; }
	void SetVulkanBindings(const std::vector<VulkanBinding>& bindings) { m_vulkanBindings = bindings; }


private:
	vk::DescriptorSetLayout m_descriptorSetLayout;
	std::vector<VulkanBinding> m_vulkanBindings;
	std::vector<vk::DescriptorSetLayoutBinding> m_allVkBindings;
};

struct VulkanConstant
{
	VulkanConstant() = default;
	~VulkanConstant() = default;

	std::string constantName;
	uint32_t offset;
	uint32_t size;
};

class VulkanPushConstantLayout : public PushConstantLayout
{
public:
	VulkanPushConstantLayout() = default;
	virtual ~VulkanPushConstantLayout() override = default;

public:
	vk::PushConstantRange GetHandle() { return m_pushConstantRange; }
	std::vector<VulkanConstant> GetVulkanConstants() { return m_vulkanConstants; }
	VulkanConstant GetVulkanConstant(std::string name);
	void Clear();

// RHI Setter
public:
	void SetRHIName(std::string name) { m_name = name; }
	void SetRHISize(uint32_t size) { m_size = size; }
	void SetRHIOffset(uint32_t offset) { m_offset = offset; }
	void SetRHIStage(ShaderStage stage) { m_stage = stage; }
	void SetRHIConstants(std::vector<RawPushConstantBinding> constants) { m_constants = constants; }
	void SetRHIAttributes(const std::vector<RawAttribute>& attributes) { m_attributes = attributes; }

// Vulkan Setter
public:
	void SetHandle(vk::PushConstantRange range) { m_pushConstantRange = range; }
	void SetVulkanConstants(const std::vector<VulkanConstant>& constants) { m_vulkanConstants = constants; }

private:
	vk::PushConstantRange m_pushConstantRange;
	std::vector<VulkanConstant> m_vulkanConstants;
};

class VulkanPipelineLayout : public PipelineLayout
{
public:
	VulkanPipelineLayout() = default;
	virtual ~VulkanPipelineLayout() override = default;

public:
	vk::PipelineLayout GetHandle() { return m_layout; }

	void SetHandle(vk::PipelineLayout layout) { m_layout = layout; }

private:
	vk::PipelineLayout m_layout;
};

END_NAMESPACE_CORE