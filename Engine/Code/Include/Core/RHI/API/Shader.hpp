#pragma once

#include "CoreModule.hpp"
#include "RHI/API/RHI.hpp"
#include "RHI/API/ShaderResources.hpp"

#include <vector>
#include <string>

BEGIN_NAMESPACE_CORE

class Shader
{
    friend class ShaderCompiler;

public:
    virtual ~Shader();

    KAPI ShaderStage GetShaderStage() const { return m_type; }
    KAPI std::string GetShaderName() const { return m_name; }

    KAPI const std::vector<RawDescriptorSet>& GetDescriptors() const { return m_descriptors; }

    KAPI const std::vector<RawPushConstant>& GetPushConstants() const { return m_pushConstants; }

    KAPI const std::vector<VertexAttributeLayout>& GetVertexAttributes() const { return m_vertexAttributes; }

    KAPI const std::vector<VertexBindingLayout>& GetVertexBindings() const { return m_vertexBindings; }

    KAPI bool IsGlobalLayout() const { return m_isGlobalLayout; }
    KAPI bool UsesGlobalLayout() const { return m_usesGlobalLayout; }
    KAPI const std::vector<RawAttribute>& GetAttributes() const { return m_attributes; }

    KAPI const VertexAttributeLayout GetVertexAttributeLayout(const std::string& name) const;

    void SetShaderName(const std::string& name) { m_name = name; }
    void SetShaderStage(const ShaderStage& type) { m_type = type; }
    void SetDescriptors(const std::vector<RawDescriptorSet>& descriptors) { m_descriptors = descriptors; }
    void SetPushConstants(const std::vector<RawPushConstant>& pushConstants) { m_pushConstants = pushConstants; }
    void SetVertexAttributes(const std::vector<VertexAttributeLayout>& vertexAttributes) { m_vertexAttributes = vertexAttributes; }
    void SetVertexBindings(const std::vector<VertexBindingLayout>& vertexBindings) { m_vertexBindings = vertexBindings; }
    void SetIsGlobalLayout(const bool isGlobalLayout) { m_isGlobalLayout = isGlobalLayout; }
    void SetUsesGlobalLayout(const bool usesGlobalLayout) { m_usesGlobalLayout = usesGlobalLayout; }
    void SetAttributes(const std::vector<RawAttribute>& attributes) { m_attributes = attributes; }

protected:
    std::string m_name;
    ShaderStage m_type{};
    std::vector<RawAttribute> m_attributes{};
	std::vector<RawDescriptorSet> m_descriptors{};
	std::vector<RawPushConstant> m_pushConstants{};
    std::vector<VertexAttributeLayout> m_vertexAttributes{};
    std::vector<VertexBindingLayout> m_vertexBindings{};
    bool m_isGlobalLayout = false;
    bool m_usesGlobalLayout = false;
};

END_NAMESPACE_CORE