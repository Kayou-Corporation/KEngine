#pragma once

#include <string>
#include <vector>

#include "CoreRuntimeModule.hpp"

#include "RHI/API/RHI.hpp"
#include "RHI/API/Shader.hpp"
#include "RHI/API/DescriptorSet.hpp"
#include "RHI/API/PushConstant.hpp"
#include "ResourceReference.hpp"

namespace Kayou::Renderer3D
{
    class ShadersDataTable;
}

BEGIN_NAMESPACE_CORERUNTIME

///* ShaderCache :
// *
// * This structure holds the information about a shader cache and the actual objects.
// *
// */
struct ShaderCache
{
    ShaderCache() = default;
    ~ShaderCache() = default;

    /// Description of the cache
    ResourceID ID;
    ShaderResourceType type;
    std::string shaderSource;

    /// Resources associated with the cache
    Core::DescriptorSetHandle descriptorSets;
    Core::PushConstantHandle pushConstants;
};


/*
 *
 * Hold the scene descriptors
 *
 */
class SceneShadersCache
{
public:
    SceneShadersCache();
    ~SceneShadersCache() = default;

    void SetDataTable(Renderer3D::ShadersDataTable* dataTable)
    {
        m_dataTable = dataTable;
    }

    void InvalidateDataTable()
    {
        m_dataTable = nullptr;
    }

    // std::vector<ShaderResourceReference> CreateResourceCache(EntityID ownwerID, std::string ownerName, std::vector<std::string> shadersName);
    //
    //
     //void CreateResourceCache(const ShaderResourceReference& resource, const std::string& shaderName);
    //void DestroyResourceCache(ResourceID id);

    //ShaderCache GetResourceCache(ResourceID id)
    //{
    //    if (m_cacheMap.find(id) == m_cacheMap.end())
    //    {
    //        spdlog::error("SceneShadersCache::GetResourceCache : Invalid resource ID, no cache found for this resource");
    //        return ShaderCache();
    //    }
//
    //    uint32_t cacheIndex = m_cacheMap[id];
    //    return m_cache[cacheIndex];
    //}

private:
    bool MatchDescriptorSetSubResourceWithBinding(Core::Binding binding, const DescriptorSetSubResource& resource);
    bool MatchPushConstantSubResourceWithBinding(Core::PushConstantBinding binding, const PushConstantSubResource& resource);

    Renderer3D::ShadersDataTable* m_dataTable;

    std::vector<ShaderCache> m_cache;
    std::unordered_map<ResourceID, uint32_t> m_cacheMap;

    // Pool managment :
    Core::DescriptorPoolHandle m_globalPool;
    std::unordered_map<ResourceID, Core::DescriptorPoolHandle> m_specialResourcesPool;
};

END_NAMESPACE_CORERUNTIME