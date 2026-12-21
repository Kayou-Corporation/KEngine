#pragma once

#include <string>

#include "CoreRuntimeModule.hpp"
#include "RHI/API/RHI.hpp"

#include "Utils/UniqueID.hpp"
#include "Scene/Scene.hpp"

BEGIN_NAMESPACE_CORERUNTIME


// --------------- BEGIN TAGS --------------- //

// A tag to represent a resource :
struct ResourceTag{};
using ResourceID = Core::KHandle<ResourceTag>;

// A tag to represent a shader resource (either 1 DescriptorSet or 1 PushConstant)
struct ShaderCacheTag{};
using ShaderCacheID = Core::KHandle<ShaderCacheTag>;

// A tag to represent a scene resource (either a buffer, an image or raw data(void*))
struct SceneCaheTag{};
using SceneCacheID = Core::KHandle<SceneCaheTag>;

// --------------- END TAGS --------------- //

// Represent the resource frequency of use and update
enum class ResourceScope
{
    Context  = 0, // Context (rendering context resources (boundless textures, boundless samplers, SSBO positions)
    World    = 1, // World (Camera, lights, etc...)
    Group    = 2, // Group (Common data for a certain pipeline)
    Object   = 3  // per object (push constants, dynamic UBOs, etc...)
};

// --------------- BEGIN SHADER RESOURCE --------------- //

// Represent the type of resource
enum class ShaderResourceType
{
    DescriptorSet,
    PushConstant
};

//struct DescriptorSetSubResource
//{
//    std::string                    subResourceName;
//    uint32_t                       subResourceBindingID;
//    Core::DescriptorType           bindingType;
//    uint32_t                       bindingCount;
//};
//
//struct PushConstantSubResource
//{
//    std::string                    subResourceName;
//    Core::ShaderDataType           dataType;
//    uint32_t                       dataOffset;
//    uint32_t                       dataSize;
//};

struct ShaderResourceReference
{
    ResourceID                               ownerID;
    std::string                              ownerName;

    ShaderCacheID                            resourceID;
    std::string                              resourceName;

    ShaderResourceType                      resourceType;
    ResourceScope                           resourceScope;


    // Maybe reimplement this ? not sure
    // Can only use one at a time
    //std::vector<DescriptorSetSubResource>  descriptorSetSubResources;
    //std::vector<PushConstantSubResource>   pushConstantSubResources;
};


// --------------- END SHADER RESOURCE --------------- //


// --------------- BEGIN SCENE RESOURCE REFERENCE --------------- //

enum class SceneResourceType
{
    Buffer,
    Image,
    Sampler,
    RawData
};

struct SceneResourceReference
{
    ResourceID                               ownerID;
    std::string                              ownerName;

    SceneCacheID                             resourceID;
    std::string                              resourceName;
    SceneResourceType                        resourceType;

};

// --------------- END SCENE RESOURCE REFERENCE --------------- //


// --------------- BEGIN RESOURCE REFERENCE --------------- //

struct ResourceReference
{
    EntityID                            ownerId;   // Which Entity identified by ID it belong to
    std::string                         ownerName; // Which Entity identified by name it belong to

    // Resource
    ResourceID                          resourceID;   // Unique ID of the resource
    std::string                         resourceName; // Resource name
    ResourceScope                       resourceScope; // Resource scope

    ShaderResourceReference             shaderResourceReference;
    std::vector<SceneResourceReference> sceneResourceReferences;
};

// --------------- END RESOURCE REFERENCE --------------- //


END_NAMESPACE_CORERUNTIME