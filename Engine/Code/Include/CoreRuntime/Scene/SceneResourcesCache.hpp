#pragma once

#include <vector>

#include "CoreRuntimeModule.hpp"
#include "ResourceReference.hpp"
#include "SceneShadersCache.hpp"
#include "Memory/KSharedPtr.hpp"

BEGIN_NAMESPACE_CORERUNTIME

class Scene;

/*
 *
 * Hold the scene buffers & images
 *
 */
class SceneResourcesCache
{
public:
    SceneResourcesCache() = default;
    ~SceneResourcesCache() = default;

    void SetShadersCache(SceneShadersCache* shadersCache)
    {
        m_weakSceneShadersCache = shadersCache;
    }

    void InvalidateShadersCache()
    {
        m_weakSceneShadersCache = nullptr;
    }

    std::vector<SceneResourcesCache> CreateOwnerlessResourceCache(const ShaderResourceReference& shaderResourceReference);

private:
    SceneShadersCache* m_weakSceneShadersCache = nullptr;
};

END_NAMESPACE_CORERUNTIME