#include "RHI/API/PipelineCommon.hpp"

#include "spdlog/spdlog.h"

BEGIN_NAMESPACE_CORE

const std::vector<std::string> DescriptorSetLayout::GetBindingsNames() const
{
	std::vector<std::string> allNames;
	allNames.reserve(m_bindings.size());
	for (const RawDescriptorSetBinding& binding : m_bindings)
	{
		allNames.push_back(binding.name);
	}
	return allNames;
}

const std::unordered_map<DescriptorType, uint32_t> DescriptorSetLayout::GetBindingsRange() const
{
	std::unordered_map<DescriptorType, uint32_t> bindingRange;
	for (const RawDescriptorSetBinding& binding : m_bindings)
	{
		bindingRange[binding.type] = binding.count;
	}
	return bindingRange;
}

DescriptorSetLayoutHandle PipelineLayout::GetDescriptorSetLayout(std::string name) const
{
	for (const DescriptorSetLayoutHandle& DescriptorSetLayout : m_descriptorsLayouts)
	{
		if (DescriptorSetLayout->GetName() == name)
		{
			return DescriptorSetLayout;
		}
	}

	spdlog::warn("DescriptorSetLayout {} doesn't exist in this pipeline layout", name);

	DescriptorSetLayoutHandle EmptyDescriptorSetLayout = Core::MakeShared<DescriptorSetLayout>();
	return EmptyDescriptorSetLayout;
}

DescriptorSetLayoutHandle PipelineLayout::GetDescriptorSetLayout(uint32_t index) const
{
	for (const DescriptorSetLayoutHandle& DescriptorSetLayout : m_descriptorsLayouts)
	{
		if (DescriptorSetLayout->GetIndex() == index)
		{
			return DescriptorSetLayout;
		}
	}

	spdlog::warn("DescriptorSetLayout index {} doesn't exist in this pipeline layout", index);

	DescriptorSetLayoutHandle EmptyDescriptorSetLayout = Core::MakeShared<DescriptorSetLayout>();
	return EmptyDescriptorSetLayout;
}

std::vector<std::string> PipelineLayout::GetAllDescriptorSetsLayoutsNames() const
{
	std::vector<std::string> allDescriptorSetsLayoutsNames;
	for (const DescriptorSetLayoutHandle& DescriptorSetLayout : m_descriptorsLayouts)
	{
		allDescriptorSetsLayoutsNames.push_back(DescriptorSetLayout->GetName());
	}

	return allDescriptorSetsLayoutsNames;
}

uint32_t PipelineLayout::GetDescriptorSetLayoutIndex(std::string name) const
{
	for (const DescriptorSetLayoutHandle& DescriptorSetLayout : m_descriptorsLayouts)
	{
		if (DescriptorSetLayout->GetName() == name)
		{
			return DescriptorSetLayout->GetIndex();
		}
	}

	spdlog::warn("DescriptorSetLayout {} doesn't exist in this pipeline layout", name);
	return 0;
}

PushConstantLayoutHandle PipelineLayout::GetPushConstantLayouts(std::string name) const
{
	for (const PushConstantLayoutHandle& PushConstantLayout : m_pushConstantsLayouts)
	{
		if (PushConstantLayout->GetName() == name)
		{
			return PushConstantLayout;
		}
	}

	spdlog::warn("PushConstantLayout {} doesn't exist in this pipeline layout", name);

	PushConstantLayoutHandle EmptyPushConstantLayout = Core::MakeShared<PushConstantLayout>();
	return EmptyPushConstantLayout;
}

END_NAMESPACE_CORE