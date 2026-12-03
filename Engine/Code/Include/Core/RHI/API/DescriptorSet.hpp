#pragma once
#include <string>

#include "CoreModule.hpp"
#include "Export.hpp"
#include "Shader.hpp"

BEGIN_NAMESPACE_CORE

#define MAX_DESCRIPTORSETARRAY_SIZE 64

class DescriptorSet
{
public:
    DescriptorSet() = delete;
    DescriptorSet(std::string name) { m_name = name; }
    virtual ~DescriptorSet() = default;

    KAPI std::string GetName() const {return m_name; }

    KAPI const std::vector<Binding>& GetBindings() const { return m_bindings; }

protected:
    std::string m_name;

    std::vector<Binding> m_bindings;
    bool hasBoundless = false;
};

END_NAMESPACE_CORE