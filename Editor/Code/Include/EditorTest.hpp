#pragma once
#include <vector>

#include "CoreModule.hpp"
#include "RHI/API/Syncronisation.hpp"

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