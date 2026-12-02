#include "Scene/SceneRenderer.hpp"

BEGIN_NAMESPACE_CORERUNTIME

void SceneRenderer::OpenScene(Scene *scene)
{
    if (!scene)
    {
        spdlog::error("SceneRenderer::OpenScene : Invalid scene pointer");
        return;
    }

    m_weakSceneReference = scene;
    m_currentSceneShadersCache = Core::KUniquePtr<SceneShadersCache>(new SceneShadersCache());
    m_currentSceneResourcesCache = Core::KUniquePtr<SceneResourcesCache>(new SceneResourcesCache());

    m_currentSceneShadersCache->BuildSceneCache(scene);
    //m_currentSceneResourcesCache->BuildSceneCache(Core::KSharedPtr<Scene>(scene));
}

void SceneRenderer::CloseScene()
{
    m_currentSceneShadersCache->DestroySceneCache();
    //m_currentSceneResourcesCache->DestroySceneCache();

    m_currentSceneShadersCache = nullptr;
    m_currentSceneResourcesCache = nullptr;
    m_weakSceneReference = nullptr;
}

void SceneRenderer::PrepareSceneDraw()
{

}

END_NAMESPACE_CORERUNTIME