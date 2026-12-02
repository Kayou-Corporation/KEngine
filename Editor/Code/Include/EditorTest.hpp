#pragma once
#include <vector>

#include "CoreModule.hpp"
#include "Renderer3D.hpp"
#include "Memory/KUniquePtr.hpp"
#include "RHI/API/Syncronisation.hpp"

//#include "Scene/Scene.hpp"
//#include "Scene/SceneRenderer.hpp"

BEGIN_NAMESPACE_KAYOU

class EditorTest
{
public:
    void Init();
    void Shutown();
    void Run();

private:
    void PrepareRendering();
    void CleanupRendering();
    void Render();

    /// Temporary :
    void Temporary_Setup();
    //Core::KUniquePtr<CoreRuntime::Scene> m_currentScene;
    //Core::KUniquePtr<CoreRuntime::SceneRenderer> m_currentSceneRenderer;
    
    Core::KUniquePtr<Renderer3D::Renderer3D> m_renderer3D;

    /// Rendering target & acquisition
    Core::SwapchainHandle m_swapchain;
    std::vector<Core::ImageHandle> m_colorRenderTargets;
    Core::ImageHandle m_depthRenderTarget;
    std::vector<Core::SemaphoreHandle> m_imageAvailablesSemaphores;
    std::vector<Core::SemaphoreHandle> m_renderFinishedSemaphores;
    uint32_t m_swapchainImageCount;

    // Runtime syncronisation :
    uint64_t m_frameCounter;
    Core::SemaphoreHandle m_frameTimelineSemaphore;

};

END_NAMESPACE_KAYOU