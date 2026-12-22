#pragma once

#include <vector>

#include "RHI/API/DescriptorSet.hpp"

#include "VulkanPipelineCommon.hpp"

BEGIN_NAMESPACE_CORE

class VulkanDescriptorSet : public DescriptorSet
{
public:
    VulkanDescriptorSet() = delete;
    VulkanDescriptorSet(std::string name) : DescriptorSet(name) {}
    ~VulkanDescriptorSet() override = default;

    vk::DescriptorSet GetHandle() { return m_handle; }
    std::vector<VulkanBinding> GetVulkanBindings() { return m_vulkanBindings; }

// RHI Setter
public:
    void SetRHIIndex(uint32_t index) { m_index = index; }
    void SetRHIHasBoundless(bool hasBoundless) { m_hasBoundless = hasBoundless; }
    void SetRHIBindings(const std::vector<RawDescriptorSetBinding>& bindings) { m_bindings = bindings; }
    void SetRHIAttributes(const std::vector<RawAttribute>& attributes) { m_attributes = attributes; }

// Vulkan Setter
public:
    void SetHanlde(vk::DescriptorSet descriptorSet) { m_handle = descriptorSet; }
    void SetVulkanBindings(std::vector<VulkanBinding>& bindings) { m_vulkanBindings = bindings; }

private:
    vk::DescriptorSet m_handle;

    std::vector<VulkanBinding> m_vulkanBindings;
};

END_NAMESPACE_CORE