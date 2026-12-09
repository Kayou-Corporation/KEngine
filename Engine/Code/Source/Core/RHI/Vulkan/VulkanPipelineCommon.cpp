#include "RHI/Vulkan/VulkanPipelineCommon.hpp"

#include "spdlog/spdlog.h"

BEGIN_NAMESPACE_CORE
	VulkanBinding VulkanDescriptorSetLayout::GetBinding(std::string name)
{
	for (const VulkanBinding& binding : m_bindings)
	{
		if (binding.name == name)
		{
			return binding;
		}
	}

	spdlog::warn("Binding {} doesn't exist in this descriptor set layout", name);
	return VulkanBinding();
}

VulkanBinding VulkanDescriptorSetLayout::GetBinding(uint32_t bindingIndex)
{
	for (const VulkanBinding& binding : m_bindings)
	{
		if (binding.binding.binding == bindingIndex)
		{
			return binding;
		}
	}

	spdlog::warn("Binding index {} doesn't exist in this descriptor set layout", bindingIndex);
	return VulkanBinding();
}

std::vector<std::string> VulkanDescriptorSetLayout::GetAllBindingsNames()
{
	std::vector<std::string> allDescriptorSetsLayoutsNames;
	for (const VulkanBinding& binding : m_bindings)
	{
		allDescriptorSetsLayoutsNames.push_back(binding.name);
	}

	return allDescriptorSetsLayoutsNames;
}

std::vector<vk::DescriptorSetLayoutBinding>& VulkanDescriptorSetLayout::GetAllVulkanBindings()
{
	if (m_vulkanBindings.empty())
	{
		for (const VulkanBinding& vulkanBinding : m_bindings)
		{
			m_vulkanBindings.push_back(vulkanBinding.binding);
		}
	}

	return m_vulkanBindings;
}

VulkanConstant VulkanPushConstantLayout::GetConstant(std::string name)
{
	for (const VulkanConstant& constant : m_constants)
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
	m_totalSize = 0;
	m_bindings.clear();
	m_constants.clear();
	m_pushConstantRange = vk::PushConstantRange();
}

END_NAMESPACE_CORE
