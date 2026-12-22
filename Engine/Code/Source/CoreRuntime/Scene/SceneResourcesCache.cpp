#include "Scene/SceneResourcesCache.hpp"
#include "RHI/API/Sampler.hpp"

BEGIN_NAMESPACE_CORERUNTIME
std::vector<SceneResourcesCache> SceneResourcesCache::CreateOwnerlessResourceCache(const ShaderResourceReference& shaderResourceReference)
{
    if (m_weakSceneShadersCache == nullptr)
    {
        spdlog::error("SceneResourcesCache::CreateOwnerlessResourceCache : Invalid SceneShadersCache pointer");
        return {};
    }

    ShaderCache& shaderCache = m_weakSceneShadersCache->GetShaderCache(shaderResourceReference.resourceID);

    std::vector<SceneResourcesCache> sceneResourcesCache;
    // TODO : Implement this
    if (shaderCache.type == ShaderResourceType::DescriptorSet)
    {
        const std::vector<Core::RawDescriptorSetBinding>& bindings = shaderCache.descriptorSets->GetBindings();

        for (const Core::RawDescriptorSetBinding& binding : bindings)
        {
            // SceneResourceCache
            SceneResourcesCache resourceCache;

            // Actual cache creation
            DescriptorSetBindingKind bindingKind = GetBindingKindFromDescriptorType(binding.type);
            switch (bindingKind)
            {
                case DescriptorSetBindingKind::Buffer:
                    break;
                case DescriptorSetBindingKind::Image:
                    break;
                case DescriptorSetBindingKind::AccelerationStructure:
                    break;
                default:
                    spdlog::error("SceneResourcesCache::CreateOwnerlessResourceCache : Unsupported binding kind");
                    break;
            }

            //SceneResourcesCache resourceCache;
            //// TODO : Create the resources based on the binding type
            //sceneResourcesCache.push_back(resourceCache);
        }
    }

    if (sceneResourcesCache.empty())
    {
        spdlog::error("SceneResourcesCache::CreateOwnerlessResourceCache : No scene resources created for shader resource {}", shaderResourceReference.resourceName);
    }

    return sceneResourcesCache;
}

//Core::BufferHandle SceneResourcesCache::CreateBufferResource(const Core::Binding& binding)
//{
//    Core::BufferSpecs bufferSpecs;
//    bufferSpecs.primaryUsage = GetBufferUsageFromDescriptorType(binding.type);
//    bufferSpecs.size = binding.count * sizeof(float);
//}

Core::BufferUsage SceneResourcesCache::GetBufferUsageFromDescriptorType(Core::DescriptorType descriptorType)
{
    switch (descriptorType)
    {
        case Core::DescriptorType::UniformBuffer:
            return Core::BufferUsage::Uniform;

        case Core::DescriptorType::StorageBuffer:
            return Core::BufferUsage::Storage;

        default:
            spdlog::error("SceneResourcesCache::GetBufferUsageFromDescriptorType : Unsupported descriptor type");
            return Core::BufferUsage::Storage;
    }
}

DescriptorSetBindingKind SceneResourcesCache::GetBindingKindFromDescriptorType(Core::DescriptorType descriptorType)
{
    switch (descriptorType)
    {
        case Core::DescriptorType::SampledImage:
            return DescriptorSetBindingKind::Image;

        case Core::DescriptorType::UniformBuffer:
        case Core::DescriptorType::StorageBuffer:
            return DescriptorSetBindingKind::Buffer;

        case Core::DescriptorType::AccelerationStructure:
            return DescriptorSetBindingKind::AccelerationStructure;

        default:
            spdlog::error("SceneResourcesCache::GetBindingKindFromDescriptorType : Unsupported descriptor type");
            return DescriptorSetBindingKind::COUNT;
    }
}


END_NAMESPACE_CORERUNTIME
