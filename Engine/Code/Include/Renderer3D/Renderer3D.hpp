#pragma once

#include "Renderer3DModule.hpp"

#include "RHI/API/Swapchain.hpp"
#include "RHI/API/DescriptorPool.hpp"
#include "RHI/API/DescriptorSet.hpp"
#include <vector>

#include "GraphicPass.hpp"
#include "PipelineCache.hpp"
#include "ShadersDataTable.hpp"
#include "Memory/KUniquePtr.hpp"

BEGIN_NAMESPACE_3DRENDERER
//#define GLOBALDESCRIPTOR_FRAME_NAME "frameData"
//#define GLOBALDESCRIPTOR_DRAW_NAME "drawData"

//#define GLOBALLAYOUT_NAME "globalLayoutDefinition"
//#define GLOBALLAYOUT_MODELS_NAME "globalModels"
//#define GLOBALLAYOUT_TEXTURES_NAME "globalTextures"
//#define GLOBALLAYOUT_LAYOUT_SAMPLERS "globalSamplers"

enum DrawCommandFlag : uint32_t
{
    ColorPass = 0,
    ShadowPass = 1 << 0,
    LightingPass = 1 << 1,
    PostProcess = 1 << 2
};

enum DrawCommandOpacity
{
    Opaque,
    Transparent
};

struct SceneRenderTargets
{
    Core::ImageHandle colorTarget;
    Core::ImageHandle depthTarget;

    Core::Offset2D renderOffset;
    Core::Extent2D renderExtent;

    // Might want to add more info ?
};

struct TextureIDs
{
    uint32_t colorID = 0;

    uint32_t normalID = 0;
    uint32_t metallicID = 0;
    uint32_t roughnessID = 0;
    uint32_t AmbiantOcclusionID = 0;

    uint32_t samplerID = 0;

    bool useColorTexture = true;
    bool useNormalTexture = true;
    bool useMetallicTexture = true;
    bool useRoughnessTexture = true;
    bool useAmbiantOcclusionTexture = true;
};

struct MeshDrawCommand
{
    // Actual mesh buffer
    //BufferResourceRef vertexBuffer;
    //BufferResourceRef indexBuffer;

    // CullMode
    Core::CullMode cullMode;

    // Images formats
    Core::Format colorFormat;
    Core::Format depthFormat;

    // Depth test
    bool depthTest;
    bool depthWrite;
    Core::CompareOp depthCompareOp;

    // Mesh Constant
    uint32_t modelID = 0;
    TextureIDs texturesIDs;

    // Draw resolve info
    DrawCommandOpacity opacityType;
    RenderingType renderingType;
    DrawCommandFlag flag;

    std::vector<std::string> shaders;
};

class Renderer3D
{
public:
    Renderer3D() = delete;
    virtual ~Renderer3D();

    // !!!! Must implement this in override
    virtual void SetupRenderer() = 0;
    virtual void CleanupRenderer() = 0;
    virtual void Draw(const SceneRenderTargets& renderTargets) = 0;

    // Command record :
    void GiveCommandList(Core::CommandListHandle commandList);
    void ResetCommandList();

    Core::KSharedPtr<ShadersDataTable> GetShaderDataTable() { return m_shaderDataTable; }

protected:
    // Protected constructor
    Renderer3D(uint32_t frameInFlight);

    // !!!! Must implement this in override
    virtual void CreateShaderTable() = 0;
    virtual void DestroyShaderTable() = 0;
    virtual void ResolveRessources() = 0;

protected:
    // Info :
    uint64_t m_frameInFlight;

    // Hard data
    Core::KSharedPtr<ShadersDataTable> m_shaderDataTable;
    Core::KUniquePtr<PipelineCache> m_pipelineCache;
    std::vector<GraphicPass> m_graphicPasses;

    // Current draw info :
    Core::CommandListHandle m_currentCommandList;
    Core::ImageHandle m_currentDepthTarget;
    Core::ImageHandle m_currentColorTarget;
};

END_NAMESPACE_3DRENDERER
