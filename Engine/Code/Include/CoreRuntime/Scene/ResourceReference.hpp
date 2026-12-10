#pragma once

#include <string>

#include "CoreRuntimeModule.hpp"
#include "RHI/API/RHI.hpp"

#include "Utils/UniqueID.hpp"
#include "Scene/Scene.hpp"

BEGIN_NAMESPACE_CORERUNTIME

struct ResourceTag{};
using ResourceID = Core::KHandle<ResourceTag>;

enum class ResourceScope
{
    Context  = 0, // Context (rendering context boundless resources (textures, positions, samplers)
    World    = 1, // World (Camera, lights, etc...)
    Group    = 2, // Group (Common data for a certain pipeline)
    Object   = 3  // per object (push constants, dynamic UBOs, etc...)
};

// ------------ Shader reource --------------- //
enum class ShaderResourceType
{
    DescriptorSet,
    PushConstant
};

struct DescriptorSetSubResource
{
    std::string                    subResourceName;
    uint32_t                       subResourceBindingID;
    Core::DescriptorType           bindingType;
    uint32_t                       bindingCount;
};

struct PushConstantSubResource
{
    std::string                    subResourceName;
    Core::ShaderDataType           dataType;
    uint32_t                       dataOffset;
    uint32_t                       dataSize;
};

// Represent 1 descriptor set
struct ShaderResourceReference
{
    ResourceID                             ownerID;

    ShaderResourceType                     resourceType;

    // Can only use one at a time
    std::vector<DescriptorSetSubResource>  descriptorSetSubResources;
    std::vector<PushConstantSubResource>   pushConstantSubResources;
};

// ------------ Scene resource --------------- //
enum class SceneResourceType
{
    Buffer,
    Image,
    Sampler,
    RawData
};

struct SceneSubResource
{
    std::string             resourceName;
    SceneResourceType       resourceType;
};

struct SceneResourceReference
{
    ResourceID                             ownerID;

    std::vector<SceneSubResource>        subResources;
};


// ------------ Resource --------------- //
// Might be useless, just create sceneResourceCache from the shader cache, it hold all the informations needed.
struct ResourceReference
{
    // Owner scene object
    std::string                        ownerName;
    EntityID                           ownerId;

    // Resource
    std::string                       resourceName;
    ResourceID                        resourceID;

    ResourceScope                     resourceScope;

    ShaderResourceReference           shaderResourceReference;
    SceneResourceReference            sceneResourceReference;
};


END_NAMESPACE_CORERUNTIME