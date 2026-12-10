#pragma once

#include <string>
#include <vector>

#include "glm/glm.hpp"

#include "CoreRuntimeModule.hpp"
#include "SoftAssetReference.hpp"

#include "Memory/KSharedPtr.hpp"
#include "Utils/UniqueID.hpp"

#include "StaticMesh.hpp"
#include "Texture2D.hpp"

BEGIN_NAMESPACE_CORERUNTIME

struct EntityTag{};
using EntityID  = Core::KHandle<EntityTag>;

class Temporary_Object
{
public:
    Temporary_Object() = default;
    ~Temporary_Object() = default;

    std::string name;

    glm::mat4 model;
    glm::mat4 normal;

    AssetManager::KSoftAssetRef<CoreObject::StaticMesh> mesh;
    AssetManager::KSoftAssetRef<CoreObject::Texture2D> texture;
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

    void Temporary_AddObject(const Temporary_Object& object);

    const std::unordered_map<EntityID, Temporary_Object> GetEntities() const { return m_entities; }
    EntityID GetContextID() const { return m_contextID; }

private:
    /// Temporary :
    std::unordered_map<EntityID, Temporary_Object> m_entities;

    // ID Managment :
    Core::IDAllocator<EntityID> m_entityIdAllocator;
    EntityID m_contextID;
};

END_NAMESPACE_CORERUNTIME