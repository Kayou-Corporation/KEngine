#pragma once

#include <string>
#include <vector>

#include "CoreModule.hpp"
#include "Export.hpp"
#include "ShaderResources.hpp"

BEGIN_NAMESPACE_CORE

class PushConstant
{
public:
    virtual ~PushConstant() = default;

    KAPI std::string GetName() const { return m_name; }
    KAPI uint32_t GetSize() const { return m_size; }
    KAPI uint32_t GetOffset() const { return m_offset; }
    KAPI ShaderStage GetStage() const { return m_stage; }
    KAPI void* GetRawData() const { return rawData; }
    KAPI uint32_t GetRawDataSize() const { return rawDataSize; }

    KAPI const std::vector<RawPushConstantBinding>& GetConstants() const {return m_constants;}
    KAPI const std::vector<RawAttribute>& GetAttributes() const { return m_attributes; }

protected:
    std::string m_name;
    uint32_t m_size = 0;
    uint32_t m_offset = 0;
    ShaderStage m_stage = ShaderStage::All;
    void* rawData = nullptr;
    uint32_t rawDataSize = 0;

    std::vector<RawPushConstantBinding> m_constants;
    std::vector<RawAttribute> m_attributes;
};

END_NAMESPACE_CORE