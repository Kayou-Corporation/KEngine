#include "Scene/SceneRenderer.hpp"

#include "Scene/Scene.hpp"
#include "RHI/API/PipelineCommon.hpp"
#include "RHI/API/DescriptorPool.hpp"

#include "Scene/SceneShadersCache.hpp"

BEGIN_NAMESPACE_CORERUNTIME

void SceneRenderer::OpenScene(Scene* scene, Renderer3D::ShadersDataTable* rendererShadersDataTable)
{
    if (!scene)
    {
        spdlog::error("SceneRenderer::OpenScene : Invalid scene pointer");
        return;
    }

    if (!rendererShadersDataTable)
    {
        spdlog::error("SceneRenderer::OpenScene : Invalid renderer shaders data table pointer");
        return;
    }

    m_weakSceneReference = scene;
    m_rendererShadersDataTable = rendererShadersDataTable;

    m_currentSceneShadersCache = Core::MakeUnique<SceneShadersCache>();
    m_currentSceneShadersCache->SetDataTable(m_rendererShadersDataTable);
    //m_currentSceneResourcesCache = Core::KUniquePtr<SceneResourcesCache>();

    CreateContextResources();

}

void SceneRenderer::CloseScene()
{
    DestroyContextResources();

    m_currentSceneShadersCache->InvalidateDataTable();
    m_currentSceneShadersCache.Reset();

    m_weakSceneReference = nullptr;
}

void SceneRenderer::PrepareSceneDraw()
{
    //const std::vector<Temporary_StaticMeshModel>& m_staticMeshModels = m_weakSceneReference->GetStaticMeshModels();
    //const std::vector<Temporary_Material>& m_staticMeshesTexturesShaders = m_weakSceneReference->GetStaticMeshesTexturesShaders();
    //const std::vector<Core::KSharedPtr<CoreObject::StaticMesh>>& m_staticMeshes = m_weakSceneReference->GetStaticMeshes();
    //const std::vector<Core::KSharedPtr<CoreObject::Texture2D>>& m_staticMeshesTextures = m_weakSceneReference->GetStaticMeshesTextures();
//
    //for (uint32_t i = 0; i < m_staticMeshModels.size(); i++)
    //{
    //    Temporary_StaticMeshModel model = m_staticMeshModels[i];
    //    Temporary_Material material = m_staticMeshesTexturesShaders[i];
    //    Core::KSharedPtr<CoreObject::StaticMesh> mesh = m_staticMeshes[i];
    //    Core::KSharedPtr<CoreObject::Texture2D> texture = m_staticMeshesTextures[i];
    //}
}

void SceneRenderer::CreateContextResources()
{
    ResourceReference globalPositionsReference
    {
        GLOBALLAYOUT_LAYOUT_POSITIONS,

        m_resourceIdAllocator.Allocate(),

        ResourceScope::Context,

        ResourceType::DescriptorSet,

        {
            DescriptorSetSubResource
            {
                    "models",
                    0,
                    Core::DescriptorType::StorageBuffer,
                MAX_DESCRIPTORSETARRAY_SIZE
            }
        },

        {},

        "SceneRenderer",
        m_weakSceneReference->GetContextID()
    };
    m_contextResources.push_back(globalPositionsReference);
    m_currentSceneShadersCache->CreateResourceCache(globalPositionsReference, GLOBALLAYOUT_SHADER_NAME);

    ResourceReference globalTexturesReference
   {
       GLOBALLAYOUT_LAYOUT_TEXTURES,

       m_resourceIdAllocator.Allocate(),

       ResourceScope::Context,

       ResourceType::DescriptorSet,

       {
           DescriptorSetSubResource
           {
               "textures",
               0,
               Core::DescriptorType::SampledImage,
               MAX_DESCRIPTORSETARRAY_SIZE
           }
       },

{},

       "SceneRenderer",
       m_weakSceneReference->GetContextID()
   };
    m_currentSceneShadersCache->CreateResourceCache(globalTexturesReference, GLOBALLAYOUT_SHADER_NAME);
    m_contextResources.push_back(globalTexturesReference);

    ResourceReference globalSamplersReference
   {
       GLOBALLAYOUT_LAYOUT_SAMPLERS,

       m_resourceIdAllocator.Allocate(),

       ResourceScope::Context,

       ResourceType::DescriptorSet,

       {
           DescriptorSetSubResource
           {
               "samplers",
               0,
               Core::DescriptorType::Sampler,
               MAX_DESCRIPTORSETARRAY_SIZE
           }
       },

{},

       "SceneRenderer",
       m_weakSceneReference->GetContextID()
   };
    m_currentSceneShadersCache->CreateResourceCache(globalSamplersReference, GLOBALLAYOUT_SHADER_NAME);
    m_contextResources.push_back(globalSamplersReference);
}

void SceneRenderer::DestroyContextResources()
{
    for (const ResourceReference& resource : m_contextResources)
    {
        m_currentSceneShadersCache->DestroyResourceCache(resource.resourceID);
    }
    m_contextResources.clear();
}

END_NAMESPACE_CORERUNTIME
