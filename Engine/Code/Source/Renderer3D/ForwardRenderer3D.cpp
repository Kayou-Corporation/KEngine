#include "ForwardRenderer3D.hpp"

#include "KEngine.hpp"
#include "GraphicPass.hpp"
#include "RHI/API/Image.hpp"

BEGIN_NAMESPACE_3DRENDERER

ForwardRenderer3D::ForwardRenderer3D(uint32_t frameInFlight)
    : Renderer3D(frameInFlight)
{
    SetupRenderer();
}

ForwardRenderer3D::~ForwardRenderer3D()
{
    // Destructor of parent should be automaticely called
    CleanupRenderer();
}

// ----------- Setup ----------------- //
void ForwardRenderer3D::SetupRenderer()
{
    CreateShaderTable();

    CreateBasePass();
}

void ForwardRenderer3D::CleanupRenderer()
{
    DestroyShaderTable();

    DestroyBasePass();
}

void ForwardRenderer3D::Draw(const SceneRenderTargets& renderTargets)
{
    m_currentDepthTarget = renderTargets.depthTarget;
    m_currentColorTarget = renderTargets.colorTarget;

    // TODO : Implement :
    // Binding of context resources :
    for (auto& pass : m_graphicPasses)
    {
        pass.GiveCommandList(m_currentCommandList);

        pass.BeginPass(renderTargets.renderOffset, renderTargets.renderExtent, m_currentColorTarget, m_currentDepthTarget);



        pass.EndPass();
    }
}

void ForwardRenderer3D::CreateShaderTable()
{
    // Create the shader data table

    ShaderEntry globalLayoutShader =
    {
        "globalLayoutCompiler",
        Core::ShaderStage::Vertex,
        true,
        true
    };
    m_shaderDataTable->AddShaderEntry(globalLayoutShader, true);

    ShaderEntry baseUnlitVertex =
    {
        "ForwardRendering/forwardUnlitCommon.vert",
        Core::ShaderStage::Vertex,
        true,
        false
    };
    m_shaderDataTable->AddShaderEntry(baseUnlitVertex, true);

    ShaderEntry baseUnlitFragment =
    {
        "ForwardRendering/forwardUnlitCommon.frag",
        Core::ShaderStage::Fragment,
        true,
        false
    };
    m_shaderDataTable->AddShaderEntry(baseUnlitFragment, true);
}

void ForwardRenderer3D::DestroyShaderTable()
{
    m_shaderDataTable->RemoveAllShaderEntries();
}

void ForwardRenderer3D::ResolveRessources()
{

}

// ----------- Creation ----------------- //
void ForwardRenderer3D::CreateBasePass()
{
    // Create the base graphic pass
    GraphicPassDesc basePassDesc;
    basePassDesc.name = "BasePass";
    basePassDesc.type = PassType::ColorOpaque;

    // Base color :
    Core::RenderingAttachment colorAttachment;
    colorAttachment.image = nullptr;
    colorAttachment.layout = Core::Layout::ColorAttachment;
    colorAttachment.loadOp = Core::LoadOp::Clear;
    colorAttachment.storeOp = Core::StoreOp::Store;
    colorAttachment.clearValueColor = Core::ClearValue(0.1f, 0.1f, 0.1f, 1.0f);
    basePassDesc.colorAttachment = colorAttachment;

    // Base depth :
    Core::RenderingAttachment depthAttachment;
    depthAttachment.image = nullptr;
    depthAttachment.layout = Core::Layout::DepthStencilAttachment;
    depthAttachment.loadOp = Core::LoadOp::Clear;
    depthAttachment.storeOp = Core::StoreOp::Store;
    depthAttachment.clearValueDepth = Core::ClearValue(1.0f, 0.f, 0.f, 0.f);
    basePassDesc.depthAttachment = depthAttachment;

    GraphicPass basePass = GraphicPass(basePassDesc);

    m_graphicPasses.push_back(basePass);
}

void ForwardRenderer3D::DestroyBasePass()
{
    // TODO : Implement this
}

END_NAMESPACE_3DRENDERER
