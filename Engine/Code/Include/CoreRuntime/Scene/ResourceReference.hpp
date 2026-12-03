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
    DescriptorSetArray,
    PushConstant
};

struct SubResourceReference
{
    std::string                    subResourceName;
    uint32_t                       subResourceBindingID;
    Core::DescriptorType           bindingType;
    uint32_t                       bindingCount;
};

struct ResourceReference
{

    std::string                       resourceName;
    ResourceID                        resourceID;

    // Resource data :
    ResourceScope                     resourceScope;
    ResourceType                         resourceType;
    std::vector<SubResourceReference> subResources;

    // Owner
    std::string                        ownerName;
    EntityID                           ownerId;

};



END_NAMESPACE_CORERUNTIME