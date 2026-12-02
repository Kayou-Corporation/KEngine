#pragma once

#include "Renderer3DModule.hpp"
#include "RHI/API/RHI.hpp"

BEGIN_NAMESPACE_3DRENDERER

enum class RenderingMethod
{
    Forward,
    Deferred
};

enum class RenderingType
{
    Unlit,
    Lit
};

struct PipelineKey
{
    // Graphic ? Compute ?
    Core::PipelineType type;

    // Rendering info
    RenderingMethod renderingMethod;
    RenderingType renderingType;
    bool blendColor;

    // Image info
    Core::Format colorAttachment;
    Core::Format depthAttachment;
    Core::SampleCount sampleCount;

    // Cull info
    Core::CullMode cullMode;

    // Depth info
    bool depthTest;
    bool depthWrite;
    Core::CompareOp depthCompareOp;
    Core::PrimitiveTopology topology;

    std::vector<Core::ShaderHandle> shaders;
};

/*
 *  PipelineCache is a class to store created pipeline to get them and reuse them for different objects.
 */
class PipelineCache
{
public:
    PipelineCache() = default;
    ~PipelineCache() = default;

    Core::PipelineHandle GetOrCreatePipeline(const PipelineKey& key);

private:
    std::unordered_map<uint64_t, Core::PipelineHandle> m_cache;

    // Compute pipeline hash (id)
    uint64_t ComputeHash(const PipelineKey& key);

    // Compute a hash value
    template<typename T>
    inline void GenerateHashValue(uint64_t& seed, const T& value)
    {
        uint64_t h = static_cast<uint64_t>(std::hash<T>{}(value));

        h ^= h >> 33;
        h *= 0xff51afd7ed558ccdULL;
        h ^= h >> 33;
        h *= 0xc4ceb9fe1a85ec53ULL;
        h ^= h >> 33;

        seed ^= h + 0x9e3779b97f4a7c15ULL + (seed << 6) + (seed >> 2);
    };

};

END_NAMESPACE_3DRENDERER
