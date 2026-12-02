#include "Scene/Scene.hpp"

BEGIN_NAMESPACE_CORERUNTIME

void Scene::Temporary_AddStaticMesh(Temporary_StaticMeshModel model, Core::KSharedPtr<CoreObject::StaticMesh> mesh, Core::KSharedPtr<CoreObject::Texture2D> texture)
{
    m_staticMeshModels.push_back(model);
    m_staticMeshes.push_back(mesh);
    m_staticMeshesTextures.push_back(texture);
}

END_NAMESPACE_CORERUNTIME
