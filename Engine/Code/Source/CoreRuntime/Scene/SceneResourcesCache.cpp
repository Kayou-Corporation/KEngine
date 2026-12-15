#include "Scene/SceneResourcesCache.hpp"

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
        //const std::vector<Core::Binding>& bindings = shaderCache.descriptorSets->GetBindings();
    }
    else
    {

    }

    if (sceneResourcesCache.empty())
    {
        spdlog::error("SceneResourcesCache::CreateOwnerlessResourceCache : No scene resources created for shader resource {}", shaderResourceReference.resourceName);
    }

    return sceneResourcesCache;
}

END_NAMESPACE_CORERUNTIME
