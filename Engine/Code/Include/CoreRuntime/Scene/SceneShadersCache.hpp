#pragma once

#include <string>
#include <vector>

#include "CoreRuntimeModule.hpp"
#include "ShadersDataTable.hpp"

#include "RHI/API/DescriptorSet.hpp"
#include "RHI/API/DescriptorSetArray.hpp"

BEGIN_NAMESPACE_CORERUNTIME

class Scene;
struct SubResourceReference;
struct ResourceReference;

enum CacheType
{
    DescriptorSet,
    DescriptorSetArray,
    PushConstant
};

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
    std::string name;
    uint32_t ID;
    CacheType type;
    std::string shaderSource;

    /// Resources associated with the cache
    //std::unordered_map<>
    Core::DescriptorSetHandle descriptorSets;
    Core::DescriptorSetArrayHandle descriptorSetArray;
    // TODO : Create PushConstantHandle
    //Core::PushConstantLayoutHandle pushConstants;
};


/*
 *
 * Hold the scene descriptors, on global scene, on scope (pass), on draw (pipeline), on object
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

    void CreateResourceCache(const ResourceReference& resource, const std::string& shaderName);
    //void DestroyResourceCache(const std::string& resourceName, uint32_t resourceID);

    //void DestroySceneCache();

private:
    bool MatchResourceWithBinding(Core::Binding binding, bool isBindingArray, const SubResourceReference& resource);

    Renderer3D::ShadersDataTable* m_dataTable;

    std::vector<ShaderCache> m_cache;

    Core::DescriptorPoolHandle m_globalPool;
};

END_NAMESPACE_CORERUNTIME