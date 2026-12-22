#pragma once

#include "RHI/API/RHI.hpp"
#include "RHI/API/ShaderAttributes.hpp"

BEGIN_NAMESPACE_CORE

// ---------------- DESCRIPTOR SET ---------------- //
/**
 *  Description : Describe a DescriptorSet extracted from the shader. Only use in reflection and to create actual DescriptorSet GPU resources
 *
 */

struct RawDescriptorSetBinding
{
    uint32_t                  index = UINT32_MAX;
    std::string               name{};
    DescriptorType            type = DescriptorType::SampledImage;
    uint32_t                  dataSize = 0;
    ShaderStage               stage = ShaderStage::All;
    uint32_t                  count = 1;
    bool                      isBindlessArray = false;

    std::vector<RawAttribute> rawAttributes{};
};

// WARNING : Avoid using it outside shader compiler
struct RawDescriptorSet
{
    uint32_t                index = UINT32_MAX;
    std::string             name{};

    std::vector<RawDescriptorSetBinding> bindings{};
    std::vector<RawAttribute> rawAttributes{};
};


// ---------------- PUSH CONSTANT ---------------- //
/**
 *  Description : Describe a PushConstant set extracted from the shader. Only use in reflection and to create actual PushConstant GPU resources
 *
 */

struct RawPushConstantBinding
{
    std::string                 name{};
    ShaderDataType              type = ShaderDataType::Float32_1;
    size_t                      size = 0;
    uint32_t                    offset = 0;

    std::vector<RawAttribute>   rawAttributes{};
};

// WARNING : Avoid using it outside shader compiler
struct RawPushConstant
{
    std::string                           name{};
    size_t                                size = 0;
    uint32_t                              offset = 0;
    ShaderStage                           stage{};

    std::vector<RawPushConstantBinding>   bindings{};
    std::vector<RawAttribute>             rawAttributes{};
};


// ---------------- VERTEX ATTRIBUTE ---------------- //
/**
 *  Description : VertexAttributeLayout
 *
 */

struct VertexAttributeLayout
{
    uint32_t location = 0;
    uint32_t binding = 0;
    uint32_t offset = 0;
    ShaderDataType format = ShaderDataType::Float32_1;
    std::string name = "";

    bool operator==(const VertexAttributeLayout& other) const
    {
        if (name != other.name)
            return false;

        if (location != other.location)
            return false;

        if (binding != other.binding)
            return false;

        if (offset != other.offset)
            return false;

        if (format != other.format)
            return false;

        return true;
    }

    bool operator<(const VertexAttributeLayout& other) const
    {
        if (location != other.location)
            return location < other.location;

        if (binding != other.binding)
            return binding < other.binding;

        if (offset != other.offset)
            return offset < other.offset;

        return name < other.name;
    }
};

struct VertexBindingLayout
{
    uint32_t binding = 0;
    uint32_t stride = 0;
    VertexInputRate inputRate = VertexInputRate::PerVertex;

    bool operator==(const VertexBindingLayout& other) const
    {
        return binding == other.binding &&
            stride == other.stride &&
            inputRate == other.inputRate;
    }

    bool operator<(const VertexBindingLayout& other) const
    {
        if (binding != other.binding)
            return binding < other.binding;

        if (stride != other.stride)
            return stride < other.stride;

        return static_cast<int>(inputRate) < static_cast<int>(other.inputRate);
    }
};


END_NAMESPACE_CORE
