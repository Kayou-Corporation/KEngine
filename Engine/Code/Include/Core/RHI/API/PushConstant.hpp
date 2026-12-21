#pragma once

#include <string>
#include <vector>

#include "CoreModule.hpp"
#include "Export.hpp"

BEGIN_NAMESPACE_CORE

struct PushConstantRange
{
    std::string constantName;
    uint32_t constantSize;
    uint32_t constantOffset;
    ShaderDataType constantType;
};

class PushConstant
{
public:
    virtual ~PushConstant() = default;

    KAPI uint32_t GetTotalSize() const {return m_totalSize;}
    KAPI PushConstantRange GetConstant(std::string name) const;
    KAPI PushConstantRange GetConstant(uint32_t offset) const;
    KAPI const  std::vector<PushConstantRange>& GetAllConstants() const {return m_constants;}

protected:
    uint32_t m_totalSize = 0;
    void* rawData = nullptr;

    std::vector<PushConstantRange> m_constants;
};

END_NAMESPACE_CORE