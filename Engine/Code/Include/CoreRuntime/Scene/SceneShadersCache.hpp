#pragma once

#include <string>
#include <vector>

#include "CoreRuntimeModule.hpp"

#include "RHI/API/DescriptorSet.hpp"
#include "RHI/API/DescriptorSetArray.hpp"

BEGIN_NAMESPACE_CORERUNTIME

class Scene;

enum CacheType
{
    DescriptorSet,
    DescriptorSetArray,
    PushConstant
};

/* ShaderCache :
 *
 * This structure holds the information about a shader cache and the actual objects.
 *
 */
struct ShaderCache
{
    ShaderCache() = default;
    ~ShaderCache() = default;

    /// Description of the cache
    std::string name;
    uint32_t ID;
    CacheType type;
    std::string shaderSource;

    /// Resources associated with the cache
    //std::unordered_map<>
    std::vector<Core::DescriptorSetHandle> descriptorSets;
    std::vector<Core::DescriptorSetArrayHandle> descriptorSetArray;
    std::vector<Core::PushConstantLayoutHandle> pushConstants;
};

/*
 *
 * Hold the scene descriptors, on global scene, on scope (pass), on draw (pipeline), on object
 *
 */
class SceneShadersCache
{
public:
    SceneShadersCache() = default;
    ~SceneShadersCache() = default;

    void BuildSceneCache(Scene* scene);
    void DestroySceneCache();

private:
    std::vector<ShaderCache> m_cache;
};

END_NAMESPACE_CORERUNTIME