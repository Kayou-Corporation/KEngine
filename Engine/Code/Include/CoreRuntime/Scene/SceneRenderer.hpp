#pragma once

#include <string>

#include "CoreRuntimeModule.hpp"
//#include "StaticMesh.hpp"
//#include "Texture2D.hpp"
#include "SceneResourcesCache.hpp"
#include "SceneShadersCache.hpp"
#include "glm/glm.hpp"
#include "Memory/KUniquePtr.hpp"
#include "RHI/API/RHI.hpp"


BEGIN_NAMESPACE_CORERUNTIME

class SceneRenderer
{
public:
    SceneRenderer() = default;
    ~SceneRenderer() = default;

    void OpenScene(Scene* scene);
    void CloseScene();

    void PrepareSceneDraw();


private:
    // Store as pointer not to move, will probably impleemnt weak_pointer for this ?
    Scene* m_weakSceneReference;

    Core::KUniquePtr<SceneShadersCache> m_currentSceneShadersCache;
    Core::KUniquePtr<SceneResourcesCache> m_currentSceneResourcesCache;


};

END_NAMESPACE_CORERUNTIME
