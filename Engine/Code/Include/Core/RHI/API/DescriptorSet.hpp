#pragma once
#include <string>

#include "CoreModule.hpp"
#include "Export.hpp"
#include "ShaderResources.hpp"

BEGIN_NAMESPACE_CORE

#define MAX_DESCRIPTORSETARRAY_SIZE 64

class DescriptorSet
{
public:
    DescriptorSet() = delete;
    DescriptorSet(std::string name) { m_name = name; }
    virtual ~DescriptorSet() = default;

    KAPI std::string GetName() const {return m_name; }
    KAPI uint32_t GetIndex() const { return m_index; }
    KAPI bool GetHasBoundless() const { return m_hasBoundless; }

    KAPI const std::vector<RawDescriptorSetBinding>& GetBindings() const { return m_bindings; }
    KAPI const std::vector<RawAttribute>& GetAttributes() const { return m_attributes; }

protected:
    std::string m_name;
    uint32_t m_index;
    bool m_hasBoundless = false;

    std::vector<RawDescriptorSetBinding> m_bindings;
    std::vector<RawAttribute> m_attributes;
};

END_NAMESPACE_CORE