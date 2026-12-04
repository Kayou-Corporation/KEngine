#pragma once

#include "RHI/API/PushConstant.hpp"

BEGIN_NAMESPACE_CORE

class VulkanPushConstant : public PushConstant
{
public:
    VulkanPushConstant() = default;
    virtual ~VulkanPushConstant() override = default;

    void SetTotalSize(uint32_t size) { m_totalSize = size; }
    void SetRawData(void* data) { rawData = data; }
    void SetRange(std::vector<PushConstantRange> ranges) { m_constants = ranges; }
    void SetVkRange(vk::PushConstantRange range) { m_range = range; }

    void* GetRawData() { return rawData; }
    vk::PushConstantRange GetVkRange() { return m_range; }

protected:
    vk::PushConstantRange m_range;
};
END_NAMESPACE_CORE
