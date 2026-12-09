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
    (void)resource;
    if (!m_dataTable)
    {
        spdlog::error("SceneShadersCache::CreateResourceCache : Invalid ShadersDataTable pointer, cannot create resource cache for resource");
        return;
    }

    const Renderer3D::ShaderBindingData& shaderData = m_dataTable->GetShaderBindingData(shaderName);

    const std::vector<SubResourceReference>& resourceSubResources = resource.subResources;
    if (resource.resourceType == ResourceType::DescriptorSet)
    {
        bool foundMatch = false;
        Core::DescriptorSetLayoutHandle match;

        for (const Core::DescriptorSetLayoutHandle& layout : shaderData.descriptorSetLayouts)
        {
            const std::vector<Core::Binding>& layoutBidings = layout->GetShaderBindings();

            if (layoutBidings.size() != resourceSubResources.size())
            {
                continue;
            }

            bool matchBinding = false;
            for (uint32_t i = 0; i < resourceSubResources.size(); ++i)
            {
                matchBinding = MatchResourceWithBinding(layoutBidings[i], resourceSubResources[i]);
            }

            if (matchBinding)
            {
                foundMatch = true;
                match = layout;
                break;
            }
        }

        if (foundMatch)
        {
            if (match != nullptr)
            {
                Core::DeviceHandle device = Core::KEngine::Get().GetDevice();

                // Actual cache creation
                ShaderCache cache;
                cache.name = resource.resourceName;
                cache.ID = resource.resourceID;
                cache.type = resource.resourceType;
                cache.shaderSource = shaderName;

                Core::DescriptorSetHandle descriptor;
                if (match->GetHasBoundless())
                {
                    // Handle boundless descriptor sets
                    Core::DescriptorPoolSpecs poolSpecs;
                    poolSpecs.maxDescriptorSetsCount = 1;
                    poolSpecs.descriptors = match->GetShaderBindingsRange();
                    poolSpecs.poolForArray = true;

                    Core::DescriptorPoolHandle pool = device->CreateDescriptorPool(poolSpecs);
                    m_specialResourcesPool[resource.resourceID] = pool;

                    descriptor = device->CreateDescriptorSet(match, pool);
                }
                else
                {
                    // Handle regular descriptor sets
                    descriptor = device->CreateDescriptorSet(match, m_globalPool);
                }
                cache.descriptorSets = descriptor;

                m_cache.push_back(cache);
                m_cacheMap[resource.resourceID] = m_cache.size() - 1;
            }
        }
    }
    else // PushConstant
    {
        if (shaderData.emptyConstants)
        {
            spdlog::error("SceneShadersCache::CreateResourceCache : Shader {} has no push constant layout, cannot create resource cache for resource {}", shaderName, resource.resourceName);
            return;
        }
        //const Core::PushConstantLayoutHandle layout = shaderData.pushConstantLayouts;

        //if (layout->GetSize() != resourceSubResources.size())
        //{
        //    spdlog::error("SceneShadersCache::CreateResourceCache : Push constant layout size mismatch for shader {} and resource {}", shaderName, resource.resourceName);
        //    return;
        //}
    }
}

void SceneShadersCache::DestroyResourceCache(ResourceID id)
{
    (void)id;
    //uint32_t cacheIndex = m_cacheMap[id];
    //Core::KEngine::Get().GetDevice()->DestroyDescriptorSet(m_cache[cacheIndex].descriptorSets,);
    //m_cache.erase(m_cache.begin() + cacheIndex);
    //m_cacheMap.erase(id);
}

bool SceneShadersCache::MatchResourceWithBinding(Core::Binding binding, const SubResourceReference &resource)
{
    if (resource.subResourceBindingID != binding.index)
    {
        return false;
    }

    if (resource.bindingType != binding.type)
    {
        return false;
    }

    if (resource.bindingCount != binding.count)
    {
        return false;
    }

    return true;
}

END_NAMESPACE_CORERUNTIME
