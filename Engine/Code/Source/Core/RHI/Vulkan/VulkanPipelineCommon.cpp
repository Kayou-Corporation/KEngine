#include "RHI/Vulkan/VulkanPipelineCommon.hpp"

#include "spdlog/spdlog.h"

BEGIN_NAMESPACE_CORE
	VulkanBinding VulkanDescriptorSetLayout::GetVulkanBinding(std::string name)
{
	for (const VulkanBinding& binding : m_vulkanBindings)
	{
		if (binding.name == name)
		{
			return binding;
		}
	}

	spdlog::warn("Binding {} doesn't exist in this descriptor set layout", name);
	return VulkanBinding();
}

VulkanBinding VulkanDescriptorSetLayout::GetVulkanBinding(uint32_t bindingIndex)
{
	for (const VulkanBinding& binding : m_vulkanBindings)
	{
		if (binding.binding.binding == bindingIndex)
		{
			return binding;
		}
	}

	spdlog::warn("Binding index {} doesn't exist in this descriptor set layout", bindingIndex);
	return VulkanBinding();
}

std::vector<vk::DescriptorSetLayoutBinding>& VulkanDescriptorSetLayout::GetAllVulkanBindings()
{
	if (m_vulkanBindings.empty())
	{
		for (const VulkanBinding& vulkanBinding : m_vulkanBindings)
		{
			m_allVkBindings.push_back(vulkanBinding.binding);
		}
	}

	return m_allVkBindings;
}

VulkanConstant VulkanPushConstantLayout::GetVulkanConstant(std::string name)
{
	for (const VulkanConstant& constant : m_vulkanConstants)
	{
		if (constant.constantName == name)
		{
			return constant;
		}
	}

	spdlog::warn("Constant {} doesn't exist in this Push Constant Layout", name);
	return VulkanConstant();
}

void VulkanPushConstantLayout::Clear()
{
	m_name.clear();
	m_size = 0;
	m_offset = 0;
	m_stage = ShaderStage::All;
	m_attributes.clear();
	m_constants.clear();
	m_vulkanConstants.clear();
	m_pushConstantRange = vk::PushConstantRange();
}

END_NAMESPACE_CORE
