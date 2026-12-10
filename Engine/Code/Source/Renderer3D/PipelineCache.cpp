#include "PipelineCache.hpp"

#include "KEngine.hpp"
#include "RHI/API/GraphicsPipeline.hpp"
#include "RHI/API/PipelineCommon.hpp"

BEGIN_NAMESPACE_3DRENDERER

Core::PipelineHandle PipelineCache::GetOrCreatePipeline(const PipelineKey &key)
{
    uint64_t keyHash = ComputeHash(key);

    if (m_cache.find(keyHash) != m_cache.end())
    {
        return m_cache[keyHash];
    }

    Core::GraphicsPipelineColorBlendAttachment pipelineColorBlendAttachement{};
    if (key.blendColor)
    {
        pipelineColorBlendAttachement.blendColor = true;
        pipelineColorBlendAttachement.srcColorBlendFactor = Core::BlendFactor::SrcAlpha;
        pipelineColorBlendAttachement.dstColorBlendFactor = Core::BlendFactor::OneMinusSrcAlpha;
        pipelineColorBlendAttachement.colorBlendOperation = Core::BlendOperation::Add;
        pipelineColorBlendAttachement.srcAlphaBlendFactor = Core::BlendFactor::One;
        pipelineColorBlendAttachement.dstAlphaBlendFactor = Core::BlendFactor::OneMinusSrcAlpha;
        pipelineColorBlendAttachement.alphaBlendOperation = Core::BlendOperation::Add;
    }
    else
    {
        pipelineColorBlendAttachement.blendColor = false;
        pipelineColorBlendAttachement.srcColorBlendFactor = Core::BlendFactor::One;
        pipelineColorBlendAttachement.dstColorBlendFactor = Core::BlendFactor::Zero;
        pipelineColorBlendAttachement.colorBlendOperation = Core::BlendOperation::Add;
        pipelineColorBlendAttachement.colorWriteMask = Core::ColorComponentFlagBits::R | Core::ColorComponentFlagBits::G | Core::ColorComponentFlagBits::B | Core::ColorComponentFlagBits::A;
    }

    Core::GraphicsPipelineSpecs pipelineSpecs;
    pipelineSpecs.colorAttachmentCount = 1;
    pipelineSpecs.colorAttachmentFormats = { key.colorAttachment };
    pipelineSpecs.depthAttachment = key.depthAttachment;
    pipelineSpecs.viewportCount = 1;
    pipelineSpecs.scissorCount = 1;
    pipelineSpecs.lineWidth = 1.f;
    pipelineSpecs.cullmode = key.cullMode;
    pipelineSpecs.frontFace = Core::FrontFace::CounterClockWise;
    pipelineSpecs.SamplesCount = key.sampleCount;
    pipelineSpecs.colorBlendAttachements = { pipelineColorBlendAttachement };
    pipelineSpecs.depthTest = key.depthTest;
    pipelineSpecs.depthWrite = key.depthWrite;
    pipelineSpecs.depthCompare = key.depthCompareOp;
    pipelineSpecs.dynamicStates = { Core::DynamicState::ViewPort, Core::DynamicState::Scissor };
    pipelineSpecs.topology = key.topology;
    // TODO : Change this later to use vertex binding instead of shader maybe ?
    pipelineSpecs.shaders = key.shaders;
    //pipelineSpecs.lay

    // Create a new pipeline
    Core::DeviceHandle device = Core::KEngine::Get().GetDevice();
    Core::PipelineHandle newPipeline = device->CreateGraphicsPipeline(pipelineSpecs);
    return nullptr;
}

uint64_t PipelineCache::ComputeHash(const PipelineKey &key)
{
    uint64_t seed = 0;

    GenerateHashValue(seed, key.type);

    GenerateHashValue(seed, key.renderingMethod);
    GenerateHashValue(seed, key.renderingType);
    GenerateHashValue(seed, key.blendColor);

    GenerateHashValue(seed, key.colorAttachment);
    GenerateHashValue(seed, key.depthAttachment);
    GenerateHashValue(seed, key.sampleCount);

    GenerateHashValue(seed, key.cullMode);

    GenerateHashValue(seed, key.depthTest);
    GenerateHashValue(seed, key.depthWrite);
    GenerateHashValue(seed, key.depthCompareOp);
    GenerateHashValue(seed, key.topology);

    for (uint32_t i = 0; i < key.shaders.size(); ++i)
    {
        GenerateHashValue(seed, key.shaders[i]->GetShaderName());
    }

    return seed;
}

END_NAMESPACE_3DRENDERER
