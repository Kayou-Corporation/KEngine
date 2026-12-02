#include "Scene/Scene.hpp"

BEGIN_NAMESPACE_CORERUNTIME

void Scene::Update()
{

}

void Scene::Temporary_AddStaticMesh(Temporary_StaticMeshModel model, Temporary_Material material ,Core::KSharedPtr<CoreObject::StaticMesh> mesh, Core::KSharedPtr<CoreObject::Texture2D> texture)
{
    m_staticMeshModels.push_back(model);
    m_staticMeshesTexturesShaders.push_back(material);
    m_staticMeshes.push_back(mesh);
    m_staticMeshesTextures.push_back(texture);
}

END_NAMESPACE_CORERUNTIME
