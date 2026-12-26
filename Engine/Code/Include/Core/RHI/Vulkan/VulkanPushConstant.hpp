#pragma once

#include "RHI/API/PushConstant.hpp"

BEGIN_NAMESPACE_CORE

class VulkanPushConstant : public PushConstant
{
public:
    VulkanPushConstant() = default;
    virtual ~VulkanPushConstant() override = default;

    vk::PushConstantRange GetHandle() { return m_range; }

// RHI Setter :
public:
    void SetRHIName(std::string name) { m_name = name; }
    void SetRHISize(uint32_t size) { m_size = size; }
    void SetRHIOffset(uint32_t offset) { m_offset = offset; }
    void SetRHIStage(ShaderStage stage) { m_stage = stage; }
    void SetRHIConstants(std::vector<RawPushConstantBinding> constants) { m_constants = constants; }
    void SetRHIAttributes(const std::vector<RawAttribute>& attributes) { m_attributes = attributes; }

// Vulkan Setter:
    void SetHandle(vk::PushConstantRange range) { m_range = range; }
    void SetRawData(void* data) { rawData = data; }
    void SetRawDataSize(uint32_t size) { rawDataSize = size; }
    void SetVulkanConstants(const std::vector<VulkanConstant>& constants) { m_vkConstants = constants; }

protected:
    std::vector<VulkanConstant> m_vkConstants;
    vk::PushConstantRange m_range;
};
END_NAMESPACE_CORE
