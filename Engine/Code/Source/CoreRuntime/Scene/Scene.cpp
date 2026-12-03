#include "Scene/Scene.hpp"

BEGIN_NAMESPACE_CORERUNTIME

void Scene::Begin()
{
    m_contextID = m_entityIdAllocator.Allocate();
}

void Scene::Update()
{

}

void Scene::Close()
{
    m_entityIdAllocator.Free(m_contextID);
}

void Scene::Temporary_AddStaticMesh(Temporary_StaticMeshModel model, Temporary_Material material ,Core::KSharedPtr<CoreObject::StaticMesh> mesh, Core::KSharedPtr<CoreObject::Texture2D> texture)
{
    m_staticMeshModels.push_back(model);
    m_staticMeshesTexturesShaders.push_back(material);
    m_staticMeshes.push_back(mesh);
    m_staticMeshesTextures.push_back(texture);

    m_entityIds.push_back(m_entityIdAllocator.Allocate());
}

END_NAMESPACE_CORERUNTIME
