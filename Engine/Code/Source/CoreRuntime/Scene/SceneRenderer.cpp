#include "Scene/SceneRenderer.hpp"

#include "Scene/Scene.hpp"
#include "RHI/API/PipelineCommon.hpp"
#include "RHI/API/DescriptorPool.hpp"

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

        m_currentId,

        ResourceScope::Context,

        CacheType::DescriptorSetArray,

        {
            SubResourceReference
            {
                    "models",
                    0,
                    Core::DescriptorType::StorageBuffer,
                MAX_DESCRIPTORSETARRAY_SIZE
            }
        },

        "SceneRenderer",
        0
    };
    m_contextResources.push_back(globalPositionsReference);
    m_currentSceneShadersCache->CreateResourceCache(globalPositionsReference, GLOBALLAYOUT_SHADER_NAME);

    GenerateNextId();

    ResourceReference globalTexturesReference
   {
       GLOBALLAYOUT_LAYOUT_TEXTURES,

       m_currentId,

       ResourceScope::Context,

       CacheType::DescriptorSetArray,

       {
           SubResourceReference
           {
               "textures",
               0,
               Core::DescriptorType::SampledImage,
               MAX_DESCRIPTORSETARRAY_SIZE
           }
       },

       "SceneRenderer",
       0
   };
    m_currentSceneShadersCache->CreateResourceCache(globalTexturesReference, GLOBALLAYOUT_SHADER_NAME);
    m_contextResources.push_back(globalTexturesReference);

    GenerateNextId();

    ResourceReference globalSamplersReference
   {
       GLOBALLAYOUT_LAYOUT_SAMPLERS,

       m_currentId,

       ResourceScope::Context,

       CacheType::DescriptorSetArray,

       {
           SubResourceReference
           {
               "samplers",
               0,
               Core::DescriptorType::Sampler,
               MAX_DESCRIPTORSETARRAY_SIZE
           }
       },

       "SceneRenderer",
       0
   };
    m_currentSceneShadersCache->CreateResourceCache(globalSamplersReference, GLOBALLAYOUT_SHADER_NAME);
    m_contextResources.push_back(globalSamplersReference);

    GenerateNextId();
}

void SceneRenderer::DestroyContextResources()
{


    m_contextResources.clear();
}

void SceneRenderer::GenerateNextId()
{
    m_currentId++;
}

END_NAMESPACE_CORERUNTIME
