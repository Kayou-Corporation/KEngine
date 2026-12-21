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
    ShaderCacheID ID;
    ShaderResourceType type;
    std::string shaderSource;
    bool useSpecialPool;

    /// Resources associated with the cache
    /// Only use one at a time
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

    //std::vector<ShaderResourceReference> CreateResourcesCache(ResourceID ownwerID, std::string ownerName, std::vector<std::string> shadersName, std::vector<ResourceScope> excludeResourceScope);
    std::vector<ShaderResourceReference> CreateOwnerlessResourcesCache(std::vector<std::string> shadersName, std::vector<ResourceScope> excludeResourceScope);

    ShaderCache& GetShaderCache(const ShaderCacheID& cacheID)
    {
        auto it = m_cacheMap.find(cacheID);
        if (it != m_cacheMap.end())
        {
            return it->second;
        }
        else
        {
            spdlog::error("SceneShadersCache::GetShaderCache : Could not find shader cache with");
            return m_errorCache;
        }
    }

private:
    // Get the scope
    ResourceScope GetDescriptorSetLayoutScope(const Core::DescriptorSetLayoutHandle& layout);
    ResourceScope GetPushConstantLayoutScope(const Core::PushConstantLayoutHandle& layout);

    // Ensure the descriptor can be use
    bool IsDescriptorSetLayoutFitting(const Core::DescriptorSetLayoutHandle& layout, const std::vector<ResourceScope>& excludeResourceScope);
    bool IsPushConstantLayoutFitting(const Core::PushConstantLayoutHandle& layout, const std::vector<ResourceScope>& excludeResourceScope);

    // Create the cache
    ShaderCacheID CreateDescriptorSetCache(const Core::DescriptorSetLayoutHandle& layout, const std::string& shaderName);
    ShaderCacheID CreatePushConstantCache(const Core::PushConstantLayoutHandle& layout, const std::string& shaderName);

    Renderer3D::ShadersDataTable* m_dataTable;

    std::unordered_map<ShaderCacheID, ShaderCache> m_cacheMap;

    // Pool managment :
    Core::DescriptorPoolHandle m_globalPool;
    std::unordered_map<ShaderCacheID, Core::DescriptorPoolHandle> m_specialResourcesPoolMap;

    // ID Managment :
    Core::IDAllocator<ShaderCacheID> m_resourceIdAllocator;
    ShaderCache m_errorCache;
};

END_NAMESPACE_CORERUNTIME