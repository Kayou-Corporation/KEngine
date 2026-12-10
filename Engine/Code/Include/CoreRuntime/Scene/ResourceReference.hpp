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
    Object   = 3  // per object (push constants, dynamic UBOs, etc.)
};

enum class ResourceType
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

struct ResourceReference
{

    std::string                       resourceName;
    ResourceID                        resourceID;

    // Resource data :
    ResourceScope                     resourceScope;
    ResourceType                         resourceType;

    // Can only use one at a time
    std::vector<DescriptorSetSubResource> descriptorSetSubResources;
    std::vector<PushConstantSubResource> pushConstantSubResources;

    // Owner
    std::string                        ownerName;
    EntityID                           ownerId;

};


END_NAMESPACE_CORERUNTIME