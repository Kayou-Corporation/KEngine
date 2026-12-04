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
    m_cache.reserve(64);
}

void SceneShadersCache::CreateResourceCache(const ResourceReference &resource, const std::string &shaderName)
{
    if (!m_dataTable)
    {
        spdlog::error("SceneShadersCache::CreateResourceCache : Invalid ShadersDataTable pointer, cannot create resource cache for resource");
        return;
    }

    const Renderer3D::ShaderBindingData& shaderData = m_dataTable->GetShaderBindingData(shaderName);

    // If the resource is a descriptor
    if (resource.resourceType == ResourceType::DescriptorSet || resource.resourceType == ResourceType::DescriptorSetArray)
    {
        const std::vector<SubResourceReference>& resourceSubResources = resource.subResources;

        bool foundMatch = false;
        Core::DescriptorSetLayoutHandle match;
        for (const Core::DescriptorSetLayoutHandle& layout : shaderData.descriptorSetLayouts)
        {
            if (layout->GetHasBoundless() && resource.resourceType == ResourceType::DescriptorSetArray)
            {
                const std::vector<Core::Binding>& layoutBidings = layout->GetShaderBindings();

                // Not enough bindings in this layout for the resource, we check the next
                if (layoutBidings.size() != resourceSubResources.size())
                {
                    continue;
                }

                bool matchBinding = false;
                for (uint32_t i = 0; i < resourceSubResources.size(); ++i)
                {
                    matchBinding = MatchResourceWithBinding(layoutBidings[i], true, resourceSubResources[i]);

                }

                if (!matchBinding)
                {
                    continue;
                }

                foundMatch = true;
                match = layout;
                break;

            }
            else if (!layout->GetHasBoundless() && resource.resourceType == ResourceType::DescriptorSet)
            {
                const std::vector<Core::Binding>& layoutBidings = layout->GetShaderBindings();

                // Not enough bindings in this layout for the resource, we check the next
                if (layoutBidings.size() != resourceSubResources.size())
                {
                    continue;
                }

                for (uint32_t i = 0; i < resourceSubResources.size(); ++i)
                {
                    bool matchBinding = MatchResourceWithBinding(layoutBidings[i], false, resourceSubResources[i]);

                    if (!matchBinding)
                    {
                        continue;
                    }
                }

                foundMatch = true;
                match = layout;
                break;
            }
            else
            {
                spdlog::error("PushConstant not supported for now");
            }
        }

        if (foundMatch)
        {
            Core::DeviceHandle device = Core::KEngine::Get().GetDevice();

            // Actual cache creation
            ShaderCache cache;
            cache.name = resource.resourceName;
            cache.ID = resource.resourceID;
            cache.type = resource.resourceType;
            cache.shaderSource = shaderName;

            if (resource.resourceType == ResourceType::DescriptorSetArray)
            {
                // Pool creation :
                std::unordered_map<Core::DescriptorType, uint32_t> descriptorTypeCounts;
                const std::vector<Core::Binding>& layoutBindings = match->GetShaderBindings();
                for (const Core::Binding& binding : layoutBindings)
                {
                    descriptorTypeCounts[binding.type] += binding.count;
                }

                Core::DescriptorPoolSpecs poolSpecs;
                poolSpecs.maxDescriptorSetsCount = 1;
                poolSpecs.descriptors = descriptorTypeCounts;
                poolSpecs.poolForArray = true;

                Core::DescriptorPoolHandle pool = device->CreateDescriptorPool(poolSpecs);
                m_specialResourcesPool[resource.resourceID] = pool;

                //Core::DescriptorSetArrayHandle descriptorArray = device->CreateDescriptorSetArray(match, pool, MAX_DESCRIPTORSETARRAY_SIZE);
                //cache.descriptorSetArray = descriptorArray;
                cache.descriptorSets = nullptr;

                m_cache.push_back(cache);
                m_cacheMap[resource.resourceID] = m_cache.size() - 1;
            }
            else if (resource.resourceType == ResourceType::DescriptorSet)
            {
                Core::DescriptorSetHandle descriptor = device->CreateDescriptorSet(match, m_globalPool);
                cache.descriptorSets = descriptor;
                //cache.descriptorSetArray = nullptr;

                m_cache.push_back(cache);
                m_cacheMap[resource.resourceID] = m_cache.size() - 1;
            }
        }
    }
}

bool SceneShadersCache::MatchResourceWithBinding(Core::Binding binding, bool isBindingArray, const SubResourceReference &resource)
{
    if (binding.type != resource.bindingType)
    {
        return false;
    }

    if (binding.name != resource.subResourceName)
    {
        return false;
    }

    if (!isBindingArray)
    {
        if (binding.count != resource.bindingCount)
        {
            return false;
        }
    }

    return true;
}

//void SceneShadersCache::DestroyResourceCache(const std::string &resourceName, uint32_t resourceID)
//{
//
//}

END_NAMESPACE_CORERUNTIME
