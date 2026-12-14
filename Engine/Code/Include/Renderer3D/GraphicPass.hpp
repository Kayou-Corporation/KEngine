#pragma once

#include "Renderer3DModule.hpp"

#include "RHI/API/Renderpass.hpp"
#include <string>

#include "RHI/API/GraphicsPipeline.hpp"
#include "RHI/API/CommandList.hpp"

BEGIN_NAMESPACE_3DRENDERER

enum class PassType : uint32_t
{
    NoPass = 0,
    ColorOpaque = 1,
};
struct GraphicPassDesc
{
    // Name
    std::string name;
    PassType type = PassType::NoPass;

    // Attachments
    // Single color attachment support for now
    Core::RenderingAttachment colorAttachment;
    Core::RenderingAttachment depthAttachment;
};

class GraphicPass
{
public:
    GraphicPass() = delete;
    GraphicPass(const GraphicPassDesc& desc);
    ~GraphicPass() = default;

    void BeginPass(Core::Offset2D drawOffset, Core::Extent2D drawExtent, Core::ImageHandle colorImageTarget, Core::ImageHandle depthImageTarget);
    void EndPass();

    void GiveCommandList(Core::CommandListHandle commandList) { m_executionCommandList = commandList; }
    void ResetExecutionCommandList() { m_executionCommandList = nullptr; }

private:
    // Info
    std::string m_name;

    // Attachments :
    Core::RenderingAttachment m_colorAttachment;
    Core::RenderingAttachment m_depthAttachment;

    // OnFlight:
    Core::CommandListHandle m_executionCommandList;
};

END_NAMESPACE_3DRENDERER