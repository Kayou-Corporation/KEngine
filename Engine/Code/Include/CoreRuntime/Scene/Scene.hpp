#pragma once

#include <string>
#include <vector>

#include "CoreRuntimeModule.hpp"

#include "Memory/KSharedPtr.hpp"
#include "glm/glm.hpp"

#include "CoreObject/StaticMesh.hpp"
#include "CoreObject/Texture2D.hpp"

BEGIN_NAMESPACE_CORERUNTIME

struct Temporary_StaticMeshModel
{
    glm::mat4 model;
    glm::mat4 normal;
};

struct Temporary_Material
{
    std::vector<std::string> shaders;
};

class Scene
{
public:
    Scene() = default;
    ~Scene() = default;

    void Update();

    void Temporary_AddStaticMesh(Temporary_StaticMeshModel model, Temporary_Material material, Core::KSharedPtr<CoreObject::StaticMesh> mesh, Core::KSharedPtr<CoreObject::Texture2D> texture);

    const std::vector<Temporary_StaticMeshModel>& GetStaticMeshModels() const { return m_staticMeshModels; }
    const std::vector<Temporary_Material>& GetStaticMeshesTexturesShaders() const { return m_staticMeshesTexturesShaders; }
    const std::vector<Core::KSharedPtr<CoreObject::StaticMesh>>& GetStaticMeshes() const { return m_staticMeshes; }
    const std::vector<Core::KSharedPtr<CoreObject::Texture2D>>& GetStaticMeshesTextures() const { return m_staticMeshesTextures; }

private:
    /// Temporary :
    std::vector<Temporary_StaticMeshModel> m_staticMeshModels;
    std::vector<Temporary_Material> m_staticMeshesTexturesShaders;
    std::vector<Core::KSharedPtr<CoreObject::StaticMesh>> m_staticMeshes;
    std::vector<Core::KSharedPtr<CoreObject::Texture2D>> m_staticMeshesTextures;
};

END_NAMESPACE_CORERUNTIME