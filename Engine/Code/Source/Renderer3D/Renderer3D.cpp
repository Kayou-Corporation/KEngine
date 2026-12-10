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
    m_shaderDataTable = Core::MakeShared<ShadersDataTable>();
    m_pipelineCache = Core::MakeUnique<PipelineCache>();

}

// Destructor (public)
Renderer3D::~Renderer3D()
{
    Core::DeviceHandle device = Core::KEngine::Get().GetDevice();

    device->WaitIdle();

    m_pipelineCache.Reset();
    m_shaderDataTable.Reset();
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

END_NAMESPACE_3DRENDERER
