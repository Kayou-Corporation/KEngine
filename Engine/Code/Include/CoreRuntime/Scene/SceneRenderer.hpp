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

#include "SceneShadersCache.hpp"
#include "SceneResourcesCache.hpp"
#include "ShadersDataTable.hpp"

BEGIN_NAMESPACE_CORERUNTIME

#define GLOBALLAYOUT_SHADER_NAME "globalLayout"

#define GLOBALLAYOUT_LAYOUT_POSITIONS "globalModels"
#define GLOBALLAYOUT_LAYOUT_TEXTURES "globalTextures"
#define GLOBALLAYOUT_LAYOUT_SAMPLERS "globalSamplers"

enum class ResourceScope
{
    Context  = 0, // Context (rendering context boundless resources (textures, positions, samplers)
    World    = 1, // World (Camera, lights, etc...)
    Group    = 2, // Group (Common data for a certain pipeline)
    Object   = 3  // per object (push constants, dynamic UBOs, etc.)
};

struct SubResourceReference
{
    std::string                    subResourceName;
    uint32_t                       subResourceBindingID;
    Core::DescriptorType           bindingType;
    uint32_t                       bindingCount;
};

struct ResourceReference
{
    // Resource data :
    std::string                       resourceName;
    uint32_t                          resourceID;
    ResourceScope                     resourceScope;
    CacheType                         resourceType;
    std::vector<SubResourceReference> subResources;

    // Owner
    std::string                        ownerName;
    uint32_t                           ownerId;

};

class SceneRenderer
{
public:
    SceneRenderer() = default;
    ~SceneRenderer() = default;

    void OpenScene(Scene* scene, Renderer3D::ShadersDataTable* rendererShadersDataTable);
    void CloseScene();

    void PrepareSceneDraw();


private:
    void CreateContextResources();
    void DestroyContextResources();

    void GenerateNextId();

    // Store as pointer not to increase reference, will probably implement weak_pointer for this ?
    Scene* m_weakSceneReference;
    Renderer3D::ShadersDataTable* m_rendererShadersDataTable;

    Core::KUniquePtr<SceneShadersCache> m_currentSceneShadersCache;
    //Core::KUniquePtr<SceneResourcesCache> m_currentSceneResourcesCache;

    std::vector<ResourceReference> m_contextResources;

    uint32_t m_currentId = 0;
};

END_NAMESPACE_CORERUNTIME
