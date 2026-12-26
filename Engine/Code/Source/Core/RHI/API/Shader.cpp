#include "RHI/API/Shader.hpp"

#include <filesystem>
#include <fstream>
#include <iostream>
#include <map>
#include <spdlog/spdlog.h>

#include "RHI/API/DescriptorSet.hpp"

BEGIN_NAMESPACE_CORE

Shader::~Shader()
{
    for (RawDescriptorSet& desc : m_descriptors)
        desc.bindings.clear();

    m_descriptors.clear();
    m_vertexAttributes.clear();
    m_vertexBindings.clear();
}

const VertexAttributeLayout Shader::GetVertexAttributeLayout(const std::string& name) const
{
    for (const VertexAttributeLayout& Attribute : m_vertexAttributes)
    {
        if (Attribute.name == name)
        {
            return Attribute;
        }
    }

    VertexAttributeLayout fallback;
    fallback.name = "Empty";

    return fallback;
}

END_NAMESPACE_CORE
