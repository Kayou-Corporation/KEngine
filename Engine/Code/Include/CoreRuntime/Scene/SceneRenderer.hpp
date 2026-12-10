#pragma once


#include "CoreRuntimeModule.hpp"

#include <string>

#include "Memory/KUniquePtr.hpp"

#include "Scene.hpp"
#include "SceneShadersCache.hpp"
//#include "SceneResourcesCache.hpp"
#include "ShadersDataTable.hpp"

BEGIN_NAMESPACE_CORERUNTIME

class SceneShadersCache;

#define GLOBALLAYOUT_SHADER_NAME "globalLayout"

#define GLOBALLAYOUT_LAYOUT_POSITIONS "globalModels"
#define GLOBALLAYOUT_LAYOUT_TEXTURES "globalTextures"
#define GLOBALLAYOUT_LAYOUT_SAMPLERS "globalSamplers"

class SceneRenderer
{
public:
    SceneRenderer() = default;
    ~SceneRenderer() = default;

    void OpenScene(Scene* scene, Renderer3D::ShadersDataTable* rendererShadersDataTable);
    void Update();
    void CloseScene();

    void Record();


private:
    // Context (boundless textures & positions)
    void CreateContextResources();
    void DestroyContextResources();

    // World (Camera, lights, etc...)
    void CreateWorldResources();
    void DestroyWorldResources();

    // Group (Certain objects common per pipeline)
    //void CreateGroupsResources();
    //void DestroyGroupsResources();

    // Object (per object push constants, dynamic UBOs, etc...)
    void CreateObjectsResources();
    void DestroyObjectsResources();


    // Store as pointer not to increase reference, will probably implement weak_pointer for this ?
    Scene* m_weakSceneReference;
    Renderer3D::ShadersDataTable* m_rendererShadersDataTable;

    Core::KUniquePtr<SceneShadersCache> m_currentSceneShadersCache;
    //Core::KUniquePtr<SceneResourcesCache> m_currentSceneResourcesCache;

    std::vector<ResourceReference> m_contextResources;
    std::vector<ResourceReference> m_worldResources;
    std::vector<ResourceReference> m_groupsResources;
    std::vector<ResourceReference> m_objectsResources;

    // ID Managment :
    Core::IDAllocator<ResourceID> m_resourceIdAllocator;
};

END_NAMESPACE_CORERUNTIME
