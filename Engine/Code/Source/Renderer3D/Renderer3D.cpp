#include "Renderer3D.hpp"

#include "KEngine.hpp"

#include "GraphicPass.hpp"
#include "RHI/API/Device.hpp"
#include "RHI/API/CommandList.hpp"
#include "RHI/API/GraphicsPipeline.hpp"
#include "RHI/API/DescriptorPool.hpp"
//#include "RHI/API/DescriptorSetArray.hpp"
#include "RHI/API/Syncronisation.hpp"
#include "RHI/API/Image.hpp"

BEGIN_NAMESPACE_3DRENDERER

// Constructor (protected)
Renderer3D::Renderer3D(uint32_t frameInFlight)
    : m_frameInFlight(frameInFlight)
{
    // Create Shader Data Table Object
    shaderDataTable = Core::MakeShared<ShadersDataTable>();

    //CreateSyncronisationObjects();
}

// Destructor (public)
Renderer3D::~Renderer3D()
{
    Core::DeviceHandle device = Core::KEngine::Get().GetDevice();

    device->WaitIdle();

    shaderDataTable.Reset();

    //DestroySyncronisationObjects();
}

void Renderer3D::GiveCommandList(Core::CommandListHandle commandList)
{
    m_currentCommandList = commandList;
    m_currentCommandList->Open();
}

void Renderer3D::ResetCommandList()
{
    m_currentCommandList->Close();
    m_currentCommandList = nullptr;
}

void Renderer3D::Draw(const SceneRenderTargets& renderTargets)
{
    m_currentDepthTarget = renderTargets.depthTarget;
    m_currentColorTarget = renderTargets.colorTarget;
}

END_NAMESPACE_3DRENDERER
