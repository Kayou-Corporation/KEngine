#include "Scene/SceneRenderer.hpp"

#include "Engine/KEngine.hpp"
#include "Scene/Scene.hpp"
#include "RHI/API/PipelineCommon.hpp"
#include "RHI/API/DescriptorPool.hpp"

#include "Scene/SceneShadersCache.hpp"

BEGIN_NAMESPACE_CORERUNTIME

void SceneRenderer::OpenScene(Scene* scene, Renderer3D::Renderer3D* renderer)
{
    if (!scene)
    {
        spdlog::error("SceneRenderer::OpenScene : Invalid scene pointer");
        return;
    }

    if (!renderer)
    {
        spdlog::error("SceneRenderer::OpenScene : Invalid renderer pointer");
        return;
    }

    // Scene :
    m_weakSceneReference = scene;

    // Renderer :
    m_weakRendererReference = renderer;
    m_weakRendererShadersDataTable = renderer->GetShaderDataTable().Get();

    // Scene shaders cache :
    m_currentSceneShadersCache = Core::MakeUnique<SceneShadersCache>();
    m_currentSceneShadersCache->SetDataTable(m_weakRendererShadersDataTable);

    // Scene resources cache :
    //m_currentSceneResourcesCache = Core::KUniquePtr<SceneResourcesCache>();

    CreateContextResources();
}

void SceneRenderer::Update()
{

}

void SceneRenderer::CloseScene()
{
    DestroyContextResources();

    m_currentSceneShadersCache->InvalidateDataTable();
    m_currentSceneShadersCache.Reset();

    m_weakSceneReference = nullptr;
}

void SceneRenderer::Record()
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
    // globalShader resource :
    std::vector<ShaderResourceReference> contextResourceReference = m_currentSceneShadersCache->CreateOwnerlessResourcesCache({GLOBALLAYOUT_SHADER_NAME}, {ResourceScope::World, ResourceScope::Group, ResourceScope::Object});

    // Context :
    //EntityID contextID = m_weakSceneReference->GetContextID();
    //std::string contextName = "RenderingContext";

    // global pos
    //ResourceID globalPositionsID = m_resourceIdAllocator.Allocate();
    std::string globalPositionsName = GLOBALLAYOUT_LAYOUT_POSITIONS;
    ShaderResourceReference globalPositionsShaderResourceReference = AssociateNamelessShaderResourceToResourceReference(globalPositionsName, contextResourceReference);

    //Core::DeviceHandle device = Core::KEngine::Get().GetDevice();

    //Core::BufferSpecs SSBOPositionsSpecs;
    //SSBOPositionsSpecs.primaryUsage = Core::BufferUsage::Storage;
    //SSBOPositionsSpecs.size = MAX_OBJECT * (2 * sizeof(glm::mat4));
    //SSBOPositionsSpecs.memoryAccess = Core::MemoryAccess::Dynamic;
    //SSBOPositionsSpecs.pipelineStage = Core::PipelineStage::VertexShader;
    //SSBOPositionsSpecs.isPersistentMapped = true;
//
    //Core::BufferHandle SSBOPositions = device->CreateBuffer(SSBOPositionsSpecs);
    //void* data = SSBOPositions->GetMappedData();
    //memccpy(data, nullptr, 0, SSBOPositions->GetSize());
    //device->FlushBufferMemory(SSBOPositions, 0, SSBOPositions->GetSize());

    // global textures :
    //ResourceID globalTexturesID = m_resourceIdAllocator.Allocate();
    std::string globalTexturesName = GLOBALLAYOUT_LAYOUT_TEXTURES;
    ShaderResourceReference globalTexturesShaderResourceReference = AssociateNamelessShaderResourceToResourceReference(globalTexturesName, contextResourceReference);


    // global samplers :
    //ResourceID globalSamplersID = m_resourceIdAllocator.Allocate();
    std::string globalSamplersName = GLOBALLAYOUT_LAYOUT_SAMPLERS;
    ShaderResourceReference globalSamplersShaderResourceReference = AssociateNamelessShaderResourceToResourceReference(globalSamplersName, contextResourceReference);

    // Associate these resources to the each global.

}

void SceneRenderer::DestroyContextResources()
{
}

ShaderResourceReference SceneRenderer::AssociateNamelessShaderResourceToResourceReference(const std::string &resourceName, std::vector<ShaderResourceReference> &shaderResources)
{
    for (ShaderResourceReference& shaderResource : shaderResources)
    {
        if (shaderResource.resourceName == resourceName)
        {
            return shaderResource;
        }
    }
    spdlog::error("SceneRenderer::AssociateNamelessShaderResourceToResourceReference : Could not find shader resource with name {}", resourceName);
    return {};
}

void SceneRenderer::CreateObjectsResources()
{

}

void SceneRenderer::DestroyObjectsResources()
{

}

END_NAMESPACE_CORERUNTIME
