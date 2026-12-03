#pragma once

#include <string>
#include <vector>

#include "glm/glm.hpp"

#include "CoreRuntimeModule.hpp"

#include "Memory/KSharedPtr.hpp"
#include "Utils/UniqueID.hpp"

#include "StaticMesh.hpp"
#include "Texture2D.hpp"

BEGIN_NAMESPACE_CORERUNTIME

struct EntityTag{};
using EntityID  = Core::KHandle<EntityTag>;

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

    void Begin();
    void Update();
    void Close();

    void Temporary_AddStaticMesh(Temporary_StaticMeshModel model, Temporary_Material material, Core::KSharedPtr<CoreObject::StaticMesh> mesh, Core::KSharedPtr<CoreObject::Texture2D> texture);

    const std::vector<Temporary_StaticMeshModel>& GetStaticMeshModels() const { return m_staticMeshModels; }
    const std::vector<Temporary_Material>& GetStaticMeshesTexturesShaders() const { return m_staticMeshesTexturesShaders; }
    const std::vector<Core::KSharedPtr<CoreObject::StaticMesh>>& GetStaticMeshes() const { return m_staticMeshes; }
    const std::vector<Core::KSharedPtr<CoreObject::Texture2D>>& GetStaticMeshesTextures() const { return m_staticMeshesTextures; }
    const std::vector<EntityID>& GetEntityIds() const { return m_entityIds; }
    EntityID GetContextID() const { return m_contextID; }

private:
    /// Temporary :
    std::vector<Temporary_StaticMeshModel> m_staticMeshModels;
    std::vector<Temporary_Material> m_staticMeshesTexturesShaders;
    std::vector<Core::KSharedPtr<CoreObject::StaticMesh>> m_staticMeshes;
    std::vector<Core::KSharedPtr<CoreObject::Texture2D>> m_staticMeshesTextures;

    std::vector<EntityID> m_entityIds;

    // ID Managment :
    Core::IDAllocator<EntityID> m_entityIdAllocator;
    EntityID m_contextID;
};

END_NAMESPACE_CORERUNTIME