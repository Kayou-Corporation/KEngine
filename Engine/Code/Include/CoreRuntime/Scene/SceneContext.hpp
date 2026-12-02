#pragma once

#include "CoreRuntimeModule.hpp"

#include "Memory/KUniquePtr.hpp"

#include "Scene.hpp"
#include "SceneRenderer.hpp"
#include "SceneResourcesCache.hpp"
#include "SceneShadersCache.hpp"

BEGIN_NAMESPACE_CORERUNTIME
    class SceneManager
{
public:
    SceneManager() = default;
    ~SceneManager() = default;

    void OpenScene(const std::string& sceneName);
    void CloseScene();

private:
    // Main Object (current scene open)
    Core::KUniquePtr<Scene> m_currentScene;

    // Main object data :
    Core::KUniquePtr<SceneShadersCache> m_currentSceneShadersCache;
    Core::KUniquePtr<SceneResourcesCache> m_currentSceneResourcesCache;

    SceneRenderer m_sceneRenderer;
};

END_NAMESPACE_CORERUNTIME