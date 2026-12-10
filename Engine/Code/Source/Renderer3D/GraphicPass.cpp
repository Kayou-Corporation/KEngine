#include "GraphicPass.hpp"

#include "KEngine.hpp"
#include "RHI/API/Device.hpp"
#include "RHI/API/CommandList.hpp"
#include "RHI/API/GraphicsPipeline.hpp"
#include "RHI/API/Image.hpp"
#include "RHI/API/Syncronisation.hpp"

#include "spdlog/spdlog.h"

BEGIN_NAMESPACE_3DRENDERER

GraphicPass::GraphicPass(const GraphicPassDesc& desc)
: m_name(desc.name)
, m_colorAttachment(desc.colorAttachment)
, m_depthAttachment(desc.depthAttachment)
{

}

void GraphicPass::BeginPass(Core::Offset2D drawOffset, Core::Extent2D drawExtent, Core::ImageHandle colorImageTarget, Core::ImageHandle depthImageTarget)
{
    if (m_executionCommandList == nullptr)
    {
        spdlog::error("GraphicPass::BeginPass : m_executionCommandList is nullptr");
        return;
    }

    if (colorImageTarget == nullptr)
    {
        spdlog::error("GraphicPass::BeginPass : colorImageTarget is nullptr");
        return;
    }

    if (depthImageTarget == nullptr)
    {
        spdlog::error("GraphicPass::BeginPass : depthImageTarget is nullptr");
        return;
    }

    m_colorAttachment.image = colorImageTarget;
    m_depthAttachment.image = depthImageTarget;

    Core::RenderingInfo renderingInfo;
    renderingInfo.offset = drawOffset;
    renderingInfo.extent = drawExtent;
    renderingInfo.layerCount = 1;
    renderingInfo.colorAttachmentCount = 1;
    renderingInfo.colorAttachments = {m_colorAttachment};
    renderingInfo.depthAttachment = m_depthAttachment;

    m_executionCommandList->BeginRendering(renderingInfo);
}


void GraphicPass::EndPass()
{
    m_executionCommandList->EndRendering();
}

END_NAMESPACE_3DRENDERER
