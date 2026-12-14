#pragma once


#include "CoreRuntimeModule.hpp"

#include <string>

#include "Memory/KUniquePtr.hpp"

#include "Scene.hpp"
#include "SceneShadersCache.hpp"
//#include "SceneResourcesCache.hpp"
#include "Renderer3D/Renderer3D.hpp"

BEGIN_NAMESPACE_CORERUNTIME

class SceneShadersCache;

#define GLOBALLAYOUT_SHADER_NAME "globalLayout"

#define GLOBALLAYOUT_LAYOUT_POSITIONS "globalModels"
#define GLOBALLAYOUT_LAYOUT_TEXTURES "globalTextures"
#define GLOBALLAYOUT_LAYOUT_SAMPLERS "globalSamplers"

struct TestResourceReference
{
    // Owner :
    EntityID ownerID;
    std::string ownerName;

    // Actual Resource :
    ResourceID resourceID;
    std::string resourceName;

    // Cache :
    ShaderResourceReference shaderResourceReference;
};

class SceneRenderer
{
public:
    SceneRenderer() = default;
    ~SceneRenderer() = default;

    void OpenScene(Scene* scene, Renderer3D::Renderer3D* renderer);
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
    Renderer3D::Renderer3D* m_weakRendererReference;
    Renderer3D::ShadersDataTable* m_weakRendererShadersDataTable;

    Core::KUniquePtr<SceneShadersCache> m_currentSceneShadersCache;
    //Core::KUniquePtr<SceneResourcesCache> m_currentSceneResourcesCache;


    // Unique list of resources for the context (boundless textures, sampler, SSBO positions)
    std::pair<EntityID, std::vector<ResourceReference>> m_contextResources;

    // TODO : Implement this :
    //std::pair<EntityID, std::vector<ResourceReference>> m_worldResources;

    // List of associated resources to an entity
    std::unordered_map<EntityID, std::vector<ResourceReference>> m_objectsResources;

    // ID Managment :
    Core::IDAllocator<ResourceID> m_resourceIdAllocator;

    // Test :

};

END_NAMESPACE_CORERUNTIME
