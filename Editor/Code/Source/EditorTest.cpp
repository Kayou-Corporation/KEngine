#include "EditorTest.hpp"

#include "ForwardRenderer3D.hpp"
#include "Engine/KEngine.hpp"
#include "glm/ext/matrix_transform.hpp"
#include "RHI/API/Image.hpp"
#include "Scene/Scene.hpp"
#include "RHI/API/CommandList.hpp"

BEGIN_NAMESPACE_KAYOU

void EditorTest::Init()
{
    /*
     *  -------- ENGINE INIT
     */
    Core::KEngineSpecs engineSpecs;
    engineSpecs.windowAPI = WindowNamespace::WindowAPI::SDL;
    engineSpecs.windowWidth = 720;
    engineSpecs.windowHeight = 480;
    engineSpecs.windowName = "KEngine";
    engineSpecs.allowWindowResize = true;
    engineSpecs.version = Core::Version(0.f, 0.f, 1.f);
    engineSpecs.rendererAPI = Core::RendererAPI::Vulkan;
    engineSpecs.debugLayers = { Core::DebugLayers::Validation };
    engineSpecs.priorityQueuesThreadsCount = { {ENGINE_QUEUE_ASSET, 2}, {ENGINE_QUEUE_PHYSICS, 1} };
    Core::KEngine::Init(engineSpecs);

    /*
    *  -------- RENDERING PREPARATION
    */
    PrepareRendering();

    m_currentScene = Core::MakeUnique<CoreRuntime::Scene>();
    m_currentScene->Begin();
    Temporary_Setup();

    m_currentSceneRenderer = Core::MakeUnique<CoreRuntime::SceneRenderer>();
    m_currentSceneRenderer->OpenScene(m_currentScene.Get(), m_renderer3D->GetShaderDataTable().Get());
}

void EditorTest::Shutown()
{
    m_currentScene->Close();
    m_currentSceneRenderer->CloseScene();


    /*
    *  -------- ENGINE SHUTDOWN
    */
    Core::KEngine::Clean();
    Core::KEngine::Shutdown();
}

void EditorTest::Run()
{
    Core::KSharedPtr<WindowNamespace::Window> window = Core::KEngine::Get().GetWindow();

    while (!window->ShouldClose())
    {
        window->PollEvents();

        Core::KEngine::Update();

        m_currentScene->Update();
        m_currentSceneRenderer->Update();

        Render();
    }
}

void EditorTest::PrepareRendering()
{
    // Window interface :
    Core::KSharedPtr<WindowNamespace::Window> window = Core::KEngine::Get().GetWindow();

    // Window rendering interface :
    Core::SurfaceHandle windowSurface = Core::KEngine::Get().GetWindowSurface();

    // Device :
    Core::DeviceHandle device = Core::KEngine::Get().GetDevice();

    /// Swapchain target creation :
    Core::SwapchainSpecs swapchainSpecs;
    swapchainSpecs.surface = windowSurface;
    swapchainSpecs.extent = Core::Extent2D(window->GetWidth(), window->GetHeight());
    swapchainSpecs.imageCount = 2;
    swapchainSpecs.presentMode = Core::PresentMode::Mailbox;
    swapchainSpecs.imageFormat = Core::Format::BGRA8_SRGB;
    swapchainSpecs.isDepthEnable = true;
    swapchainSpecs.depthImageFormat = Core::Format::D32_SFLOAT;
    m_swapchain = device->CreateSwapchain(swapchainSpecs);

    /// Render targets creation
    m_colorRenderTargets = device->CreatePresentationImages(m_swapchain);

    Core::SwapchainImageSpecs depthImageSpecs;
    depthImageSpecs.imageType = Core::SwapchainImageType::Depth;
    depthImageSpecs.targetLayout = Core::Layout::DepthStencilAttachment;
    depthImageSpecs.type = Core::ImageType::Image2D;
    depthImageSpecs.usages = { Core::ImageUsage::DepthStencilAttachment };
    depthImageSpecs.viewType = Core::ImageViewType::Image2D;
    depthImageSpecs.viewAspect = Core::ImageViewAspect::Depth;
    m_depthRenderTarget = device->CreateImagesWithSwapchain(depthImageSpecs, m_swapchain);

    /// Syncronisation creation :
    m_swapchainImageCount = m_swapchain->GetImageCount();
    m_imageAvailablesSemaphores.reserve(m_swapchainImageCount);
    m_renderFinishedSemaphores.reserve(m_swapchainImageCount);

    for (uint32_t i = 0; i < m_swapchainImageCount; ++i)
    {
        Core::SemaphoreSpecs binarySpecs{};
        binarySpecs.type = Core::SemaphoreType::Binary;

        Core::SemaphoreHandle imageAvailableSemaphore = device->CreateSemaphore(binarySpecs);
        m_imageAvailablesSemaphores.push_back(imageAvailableSemaphore);

        Core::SemaphoreHandle renderFinishedSemaphore = device->CreateSemaphore(binarySpecs);
        m_renderFinishedSemaphores.push_back(renderFinishedSemaphore);
    }

    Core::SemaphoreSpecs timelineSpecs;
    timelineSpecs.type = Core::SemaphoreType::Timeline;
    m_frameTimelineSemaphore = device->CreateSemaphore(timelineSpecs);

    m_renderer3D = Core::MakeUnique<Renderer3D::ForwardRenderer3D>(m_swapchainImageCount);

}

void EditorTest::CleanupRendering()
{
    // Device :
    Core::DeviceHandle device = Core::KEngine::Get().GetDevice();
    device->WaitIdle();

    device->DestroyPresentationImages(m_colorRenderTargets);
    device->DestroyImage(m_depthRenderTarget);

    // Syncronisation cleanup
    for (uint32_t i = 0; i < m_swapchainImageCount; ++i)
    {
        device->DestroySemaphore(m_imageAvailablesSemaphores[i]);
        device->DestroySemaphore(m_renderFinishedSemaphores[i]);
    }
    device->DestroySemaphore(m_frameTimelineSemaphore);

    device->DestroySwapchain(m_swapchain);
}

// For now the whole draw process will be done in 1 command buffer
void EditorTest::Render()
{
    Core::DeviceHandle device = Core::KEngine::Get().GetDevice();


    // --------- FRAME PREPARATION --------- //
    uint32_t maxFramesInFlight = m_swapchain->GetImageCount();
    uint32_t syncIndex = m_frameCounter % maxFramesInFlight;
    if (m_frameCounter >= maxFramesInFlight)
    {
        uint64_t waitValue = m_frameCounter - maxFramesInFlight + 1;
        device->WaitForSemaphore(m_frameTimelineSemaphore, waitValue);
    }
    uint32_t imageIndex = device->AcquirreNextImage(m_swapchain, m_imageAvailablesSemaphores[syncIndex]);


    // --------- DEVICE CLEANUP --------- //
    device->RunGarbageCollector();


    // --------- MAIN COMMANDLIST SETUP --------- //
    Core::CommandListHandle mainCommandList = device->GetCommandList(Core::QueueType::Graphics);
    m_renderer3D->GiveCommandList(mainCommandList);


    // --------- SCENE RECORD --------- //
    m_currentSceneRenderer->Record();

    // --------- SCENE DRAW --------- //
    mainCommandList->TransitionImageLayout(m_colorRenderTargets[imageIndex], Core::Layout::ColorAttachment);
    mainCommandList->TransitionImageLayout(m_depthRenderTarget, Core::Layout::DepthStencilAttachment);

    Renderer3D::SceneRenderTargets renderTargets;
    renderTargets.colorTarget = m_colorRenderTargets[imageIndex];
    renderTargets.depthTarget = m_depthRenderTarget;
    renderTargets.renderOffset = Core::Offset2D(0, 0);
    Core::Extent3D extent3D = m_colorRenderTargets[imageIndex]->GetExtent();
    renderTargets.renderExtent = Core::Extent2D(extent3D.x, extent3D.y);

    m_renderer3D->Draw(renderTargets);

    mainCommandList->TransitionImageLayout(m_colorRenderTargets[imageIndex], Core::Layout::Present);

    // --------- SCENE SUBMIT --------- //
    m_renderer3D->ResetCommandList();

    uint64_t signalValue = m_frameCounter + 1;

    Core::SubmitInfo submitInfo;
    submitInfo.waitSemaphores = { m_imageAvailablesSemaphores[syncIndex] };
    submitInfo.waitSemaphoresValues = { 0 };
    submitInfo.signalSemaphores = { m_frameTimelineSemaphore, m_renderFinishedSemaphores[imageIndex] };
    submitInfo.signalSemaphoresValues = { signalValue, 0 };
    submitInfo.stage = Core::PipelineStage::ColorOutput;

    device->SubmitCommandList(mainCommandList, submitInfo);

    // --------- FRAME PRESENTATION --------- //
    Core::PresentInfo presentInfo;
    presentInfo.waitSemaphores = { m_renderFinishedSemaphores[imageIndex] };
    presentInfo.swapchain = m_swapchain;
    presentInfo.imageIndex = imageIndex;

    bool sucess = device->Present(presentInfo);

    // --------- FAIL PRESENTATION --------- //
    if (!sucess)
    {
        CleanupRendering();
        PrepareRendering();
    }

    m_frameCounter++;
}

void EditorTest::Temporary_Setup()
{
    AssetManager::KSoftAssetRef<CoreObject::StaticMesh> softVikingRoomMesh = Core::KEngine::Get().GetAsset<CoreObject::StaticMesh>("viking_room");
    AssetManager::KSoftAssetRef<CoreObject::Texture2D> softVikingRoomTexture = Core::KEngine::Get().GetAsset<CoreObject::Texture2D>("texture");

    glm::mat4 model = glm::mat4(1.0f);
    model = glm::translate(model, glm::vec3(0.0f, 0.0f, -5.0f));
    model = glm::rotate(model, glm::radians(90.f), glm::vec3(1.0f, 0, 0.0f));
    model = glm::rotate(model, glm::radians(180.f), glm::vec3(0.0f, 1.0f, 0.0f));
    model = glm::scale(model, glm::vec3(2.0f, 2.0f, 2.0f));

    glm::mat3 normalMatrix = glm::transpose(glm::inverse(glm::mat3(model)));

    CoreRuntime::Temporary_Object vikingRoom;
    vikingRoom.name = "viking_room";
    vikingRoom.model = glm::transpose(model);
    vikingRoom.normal = normalMatrix;
    vikingRoom.mesh = softVikingRoomMesh;
    vikingRoom.texture = softVikingRoomTexture;
    vikingRoom.shaders = { "forwardSharedRendering.vert", "forwardSharedRendering.frag" };

    m_currentScene->Temporary_AddObject(vikingRoom);
}

END_NAMESPACE_KAYOU
