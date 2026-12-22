#include "Scene/SceneShadersCache.hpp"

#include <winsock2.h>

#include "Engine/KEngine.hpp"
#include "Scene/Scene.hpp"
#include "Scene/SceneRenderer.hpp"
#include "Renderer3D/ShadersDataTable.hpp"

BEGIN_NAMESPACE_CORERUNTIME

SceneShadersCache::SceneShadersCache()
{
    Core::DeviceHandle device = Core::KEngine::Get().GetDevice();

    Core::DescriptorPoolSpecs poolSpecs;
    poolSpecs.maxDescriptorSetsCount = 512;
    poolSpecs.poolForArray = false;
    poolSpecs.descriptors =
        {
            { Core::DescriptorType::UniformBuffer,        256 },
            { Core::DescriptorType::UniformBufferDynamic,  64 },
            { Core::DescriptorType::StorageBuffer,        128 },
            { Core::DescriptorType::StorageBufferDynamic,  32 },
            { Core::DescriptorType::CombinedImageSampler, 256 },
            { Core::DescriptorType::SampledImage,         256 },
            { Core::DescriptorType::StorageImage,          64 },
            { Core::DescriptorType::Sampler,               64 },
        };
    m_globalPool = device->CreateDescriptorPool(poolSpecs);

    m_errorCache.ID = ShaderCacheID::Invalid;
}

std::vector<ShaderResourceReference> SceneShadersCache::CreateOwnerlessResourcesCache(std::vector<std::string> shadersName, std::vector<ResourceScope> excludeResourceScope)
{
    // List of resources (DescriptorSet or PushConstant of this shader)
    std::vector<ShaderResourceReference> shadersResources;

    for (const std::string& shaderName : shadersName)
    {
        // List of resources of this specific shader
        std::vector<ShaderResourceReference> shaderLocalResources;

        // Shader data extract from ShaderDataTable
        const Renderer3D::ShaderBindingData& shaderData = m_dataTable->GetShaderBindingData(shaderName);

        for (const Core::DescriptorSetLayoutHandle& layout : shaderData.descriptorSetLayouts)
        {
            // If the DescriptorSetLayout scope is in the list of excluded scopes, skip it
            if (!IsDescriptorSetLayoutFitting(layout, excludeResourceScope))
            {
                continue;
            }

            // Create new cache :
            ShaderCacheID cacheID = CreateDescriptorSetCache(layout, shaderName);

            // Create Cache reference :
            ShaderResourceReference resource;
            resource.ownerID = ResourceID::Invalid;
            resource.ownerName = "Ownerless";
            resource.resourceID = cacheID;
            resource.resourceName = layout->GetName();
            resource.resourceType = ShaderResourceType::DescriptorSet;
            resource.resourceScope = GetDescriptorSetLayoutScope(layout);

            shadersResources.push_back(resource);
        }

        for (const Core::PushConstantLayoutHandle& layout : shaderData.pushConstantLayouts)
        {
            // If PushConstantLayout scope is in the excludeResourceScope, skip it
            if (!IsPushConstantLayoutFitting(layout, excludeResourceScope))
            {
                continue;
            }

            // Create new cache :
            ShaderCacheID cacheID = CreatePushConstantCache(layout, shaderName);

            // Create Cache reference :
            ShaderResourceReference resource;
            resource.ownerID = ResourceID::Invalid;
            resource.ownerName = "Ownerless";
            resource.resourceID = cacheID;
            resource.resourceName = layout->GetName();
            resource.resourceType = ShaderResourceType::PushConstant;
            resource.resourceScope = GetPushConstantLayoutScope(layout);

            shadersResources.push_back(resource);
        }
    }

    return shadersResources;
}

ResourceScope SceneShadersCache::GetDescriptorSetLayoutScope(const Core::DescriptorSetLayoutHandle& layout)
{
    (void)layout;
    //TODO : FIX / REWORK
    //if (layout != nullptr)
    //{
    //    switch (layout->GetScope())
    //    {
    //        case 0:
    //            return ResourceScope::Context;
    //            break;
    //        case 1:
    //            return ResourceScope::World;
    //            break;
    //        case 2:
    //            return ResourceScope::Group;
    //            break;
    //        case 3:
    //            return ResourceScope::Object;
    //            break;
//
    //        default:
    //            spdlog::error("SceneShadersCache::GetDescriptorSetLayoutScope : Invalid layout scope value");
    //            return ResourceScope::Context;
    //    }
    //}

    spdlog::error("SceneShadersCache::GetDescriptorSetLayoutScope : Invalid layout pointer, cannot get scope");
    return ResourceScope::Context;
}

ResourceScope SceneShadersCache::GetPushConstantLayoutScope(const Core::PushConstantLayoutHandle& layout)
{
    (void)layout;
    //TODO : FIX / REWORK
    //if (layout != nullptr)
    //{
    //    switch (layout->GetScope())
    //    {
    //        case 0:
    //            return ResourceScope::Context;
    //            break;
    //        case 1:
    //            return ResourceScope::World;
    //            break;
    //        case 2:
    //            return ResourceScope::Group;
    //            break;
    //        case 3:
    //            return ResourceScope::Object;
    //            break;
//
    //        default:
    //            spdlog::error("SceneShadersCache::GetDescriptorSetLayoutScope : Invalid layout scope value");
    //            return ResourceScope::Context;
    //    }
    //}

    spdlog::error("SceneShadersCache::GetDescriptorSetLayoutScope : Invalid layout pointer, cannot get scope");
    return ResourceScope::Context;
}

bool SceneShadersCache::IsDescriptorSetLayoutFitting(const Core::DescriptorSetLayoutHandle& layout, const std::vector<ResourceScope>& excludeResourceScope)
{
    ResourceScope layoutScope = GetDescriptorSetLayoutScope(layout);

    if (std::find(excludeResourceScope.begin(), excludeResourceScope.end(), layoutScope) != excludeResourceScope.end())
    {
        return false;
    }

    return true;
}

bool SceneShadersCache::IsPushConstantLayoutFitting(const Core::PushConstantLayoutHandle &layout, const std::vector<ResourceScope>& excludeResourceScope)
{
    ResourceScope layoutScope = GetPushConstantLayoutScope(layout);

    if (std::find(excludeResourceScope.begin(), excludeResourceScope.end(), layoutScope) != excludeResourceScope.end())
    {
        return false;
    }

    return true;
}

ShaderCacheID SceneShadersCache::CreateDescriptorSetCache(const Core::DescriptorSetLayoutHandle& layout, const std::string& shaderName)
{
    if (layout == nullptr)
    {
        spdlog::error("SceneShadersCache::CreateDescriptorSet : Invalid layout pointer, cannot create descriptor set");
        return ShaderCacheID::Invalid;
    }

    // New cache infos :
    ShaderCacheID cacheID = m_resourceIdAllocator.Allocate();
    std::string cacheName = layout->GetName();
    ShaderResourceType cacheType = ShaderResourceType::DescriptorSet;

    Core::DeviceHandle device = Core::KEngine::Get().GetDevice();

    // Create the actual descriptorSet :
    Core::DescriptorSetHandle descriptorSet;
    if (layout->GetHasBoundless())
    {
        Core::DescriptorPoolSpecs poolSpecs;
        poolSpecs.maxDescriptorSetsCount = 1;
        poolSpecs.descriptors = layout->GetBindingsRange();
        poolSpecs.poolForArray = true;

        Core::DescriptorPoolHandle pool = device->CreateDescriptorPool(poolSpecs);
        m_specialResourcesPoolMap[cacheID] = pool;

        descriptorSet = device->CreateDescriptorSet(layout, pool);

    }
    else
    {
        descriptorSet = device->CreateDescriptorSet(layout, m_globalPool);
    }

    // Create the ShaderCache :
    ShaderCache newCache;
    newCache.ID = cacheID;
    newCache.type = cacheType;
    newCache.shaderSource = shaderName;
    newCache.useSpecialPool = layout->GetHasBoundless();
    newCache.descriptorSets = descriptorSet;

    m_cacheMap[cacheID] = newCache;

    return cacheID;
}

ShaderCacheID SceneShadersCache::CreatePushConstantCache(const Core::PushConstantLayoutHandle& layout, const std::string& shaderName)
{
    if (layout == nullptr)
    {
        spdlog::error("SceneShadersCache::CreatePushConstant : Invalid layout pointer, cannot create push constant");
        return ShaderCacheID::Invalid;
    }

    // New cache infos :
    ShaderCacheID cacheID = m_resourceIdAllocator.Allocate();
    std::string cacheName = layout->GetName();
    ShaderResourceType cacheType = ShaderResourceType::PushConstant;

    // Create the actual pushConstant :
    Core::DeviceHandle device = Core::KEngine::Get().GetDevice();
    Core::PushConstantHandle pushConstant = device->CreatePushConstant(layout);

    // Create the ShaderCache :
    ShaderCache newCache;
    newCache.ID = cacheID;
    newCache.type = cacheType;
    newCache.shaderSource = shaderName;
    newCache.useSpecialPool = false;
    newCache.pushConstants = pushConstant;

    m_cacheMap[cacheID] = newCache;

    return cacheID;
}

END_NAMESPACE_CORERUNTIME
