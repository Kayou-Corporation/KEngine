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

    KAPI uint32_t GetTotalSize() const {return m_totalSize;}
    KAPI RawPushConstantBinding GetConstant(std::string name) const;
    KAPI RawPushConstantBinding GetConstant(uint32_t offset) const;
    KAPI const  std::vector<RawPushConstantBinding>& GetAllConstants() const {return m_constants;}

protected:
    uint32_t m_totalSize = 0;
    void* rawData = nullptr;

    std::vector<RawPushConstantBinding> m_constants;
};

END_NAMESPACE_CORE