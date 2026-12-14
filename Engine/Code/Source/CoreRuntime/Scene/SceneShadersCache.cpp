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

//void SceneShadersCache::CreateResourceCache(const ShaderResourceReference &resource, const std::string &shaderName)
//{
//    if (!m_dataTable)
//    {
//        spdlog::error("SceneShadersCache::CreateResourceCache : Invalid ShadersDataTable pointer, cannot create resource cache for resource");
//        return;
//    }
//
//    const Renderer3D::ShaderBindingData& shaderData = m_dataTable->GetShaderBindingData(shaderName);
//
//    if (resource.resourceType == ShaderResourceType::DescriptorSet)
//    {
//        const std::vector<DescriptorSetSubResource>& resourceSubResources = resource.descriptorSetSubResources;
//
//        bool foundMatch = false;
//        Core::DescriptorSetLayoutHandle match;
//
//        for (const Core::DescriptorSetLayoutHandle& layout : shaderData.descriptorSetLayouts)
//        {
//            const std::vector<Core::Binding>& layoutBidings = layout->GetShaderBindings();
//
//            if (layoutBidings.size() != resourceSubResources.size())
//            {
//                continue;
//            }
//
//            bool matchBinding = false;
//            for (uint32_t i = 0; i < resourceSubResources.size(); ++i)
//            {
//                matchBinding = MatchDescriptorSetSubResourceWithBinding(layoutBidings[i], resourceSubResources[i]);
//            }
//
//            if (matchBinding)
//            {
//                foundMatch = true;
//                match = layout;
//                break;
//            }
//        }
//
//        if (foundMatch)
//        {
//            if (match != nullptr)
//            {
//                Core::DeviceHandle device = Core::KEngine::Get().GetDevice();
//
//                // Actual cache creation
//                ShaderCache cache;
//                cache.ID = resource.ownerID;
//                cache.type = resource.resourceType;
//                cache.shaderSource = shaderName;
//
//                Core::DescriptorSetHandle descriptor;
//                if (match->GetHasBoundless())
//                {
//                    // Handle boundless descriptor sets
//                    Core::DescriptorPoolSpecs poolSpecs;
//                    poolSpecs.maxDescriptorSetsCount = 1;
//                    poolSpecs.descriptors = match->GetShaderBindingsRange();
//                    poolSpecs.poolForArray = true;
//
//                    Core::DescriptorPoolHandle pool = device->CreateDescriptorPool(poolSpecs);
//                    m_specialResourcesPool[resource.ownerID] = pool;
//
//                    descriptor = device->CreateDescriptorSet(match, pool);
//                }
//                else
//                {
//                    // Handle regular descriptor sets
//                    descriptor = device->CreateDescriptorSet(match, m_globalPool);
//                }
//                cache.descriptorSets = descriptor;
//
//                m_cache.push_back(cache);
//                m_cacheMap[resource.ownerID] = m_cache.size() - 1;
//            }
//        }
//    }
//    else // PushConstant
//    {
//        if (shaderData.emptyConstants)
//        {
//            spdlog::error("SceneShadersCache::CreateResourceCache : Shader {} has no push constant layout", shaderName);
//            return;
//        }
//
//        const std::vector<PushConstantSubResource>& resourceSubResources = resource.pushConstantSubResources;
//
//        bool foundMatch = false;
//        Core::PushConstantLayoutHandle match;
//        for (const Core::PushConstantLayoutHandle& layout : shaderData.pushConstantLayouts)
//        {
//            const std::vector<Core::PushConstantBinding>& layoutBindings = layout->GetBindings();
//
//            if (layoutBindings.size() != resourceSubResources.size())
//            {
//                continue;
//            }
//
//            bool matchBinding = false;
//            for (uint32_t i = 0; i < resourceSubResources.size(); ++i)
//            {
//                matchBinding = MatchPushConstantSubResourceWithBinding(layoutBindings[i], resourceSubResources[i]);
//            }
//
//            if (matchBinding)
//            {
//                foundMatch = true;
//                match = layout;
//                break;
//            }
//        }
//
//        if (foundMatch)
//        {
//            if (match != nullptr)
//            {
//                Core::DeviceHandle device = Core::KEngine::Get().GetDevice();
//
//                // Actual cache creation
//                ShaderCache cache;
//                cache.ID = resource.ownerID;
//                cache.type = resource.resourceType;
//                cache.shaderSource = shaderName;
//
//                Core::PushConstantHandle pushConstant = device->CreatePushConstant(match);
//                cache.pushConstants = pushConstant;
//                m_cache.push_back(cache);
//                m_cacheMap[resource.ownerID] = m_cache.size() - 1;
//            }
//        }
//    }
//}
//
//void SceneShadersCache::DestroyResourceCache(ResourceID id)
//{
//    uint32_t cacheIndex = m_cacheMap[id];
//
//    ShaderCache& cache = m_cache[cacheIndex];
//
//    Core::DeviceHandle device = Core::KEngine::Get().GetDevice();
//    if (cache.type == ShaderResourceType::DescriptorSet)
//    {
//        if (m_specialResourcesPool.find(id) != m_specialResourcesPool.end())
//        {
//            device->DestroyDescriptorSet(cache.descriptorSets, m_specialResourcesPool[id]);
//            device->DestroyDescriptorPool(m_specialResourcesPool[id]);
//            m_specialResourcesPool.erase(id);
//        }
//        else
//        {
//            device->DestroyDescriptorSet(cache.descriptorSets, m_globalPool);
//        }
//    }
//    else // PushConstant
//    {
//        device->DestroyPushConstant(cache.pushConstants);
//    }
//
//    m_cache.erase(m_cache.begin() + cacheIndex);
//    m_cacheMap.erase(id);
//}

bool SceneShadersCache::MatchDescriptorSetSubResourceWithBinding(Core::Binding binding, const DescriptorSetSubResource &resource)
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

bool SceneShadersCache::MatchPushConstantSubResourceWithBinding(Core::PushConstantBinding binding, const PushConstantSubResource &resource)
{
    if (resource.dataType != binding.type)
    {
        return false;
    }

    if (resource.dataOffset != binding.offset)
    {
        return false;
    }

    if (resource.dataSize != binding.size)
    {
        return false;
    }

    return true;
}

END_NAMESPACE_CORERUNTIME
