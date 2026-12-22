#pragma once

#include <vector>

#include "CoreRuntimeModule.hpp"
#include "ResourceReference.hpp"
#include "SceneShadersCache.hpp"
#include "Memory/KSharedPtr.hpp"

BEGIN_NAMESPACE_CORERUNTIME

class Scene;

enum class DescriptorSetBindingKind
{
    Buffer = 0,
    Image = 1,
    AccelerationStructure = 2,

    COUNT = 3
};

struct SceneCache
{
    SceneCacheID ID;
    SceneResourceType resourceType;

    Core::BufferHandle buffer;
    Core::ImageHandle image;
    Core::SamplerHandle sampler;
    void* data;
};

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
    // General :
    DescriptorSetBindingKind GetBindingKindFromDescriptorType(Core::DescriptorType descriptorType);

    // Buffer
    //Core::BufferHandle CreateBufferResource(const Core::Binding& binding);
    Core::BufferUsage GetBufferUsageFromDescriptorType(Core::DescriptorType descriptorType);


    SceneShadersCache* m_weakSceneShadersCache = nullptr;

    std::unordered_map<SceneCacheID, SceneCache> m_cacheMap;

    Core::IDAllocator<SceneCacheID> m_resourceIdAllocator;
    SceneCache m_errorCache;
};

END_NAMESPACE_CORERUNTIME