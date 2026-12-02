#pragma once

#include "Renderer3DModule.hpp"

#include "RHI/API/Swapchain.hpp"
#include "RHI/API/DescriptorPool.hpp"
#include "RHI/API/DescriptorSetArray.hpp"
#include "RHI/API/DescriptorSet.hpp"
#include <vector>

#include "GraphicPass.hpp"
#include "ShadersDataTable.hpp"
#include "Memory/KUniquePtr.hpp"

BEGIN_NAMESPACE_3DRENDERER
#define GLOBALDESCRIPTOR_FRAME_NAME "frameData"
#define GLOBALDESCRIPTOR_DRAW_NAME "drawData"

#define GLOBALLAYOUT_NAME "globalLayout"
#define GLOBALLAYOUT_TEXTURES_NAME "globalTextures"
#define GLOBALLAYOUT_MODELS_NAME "globalModels"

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

enum RenderingType
{
    Unlit,
    Lit
};

struct SceneRenderTargets
{
    Core::ImageHandle colorTarget;
    Core::ImageHandle depthTarget;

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

    // Actual draw functions
    void Draw(const SceneRenderTargets& renderTargets);

    Core::KSharedPtr<ShadersDataTable> GetShaderDataTable() { return shaderDataTable; }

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

    // Syncro :
    uint64_t m_frameCounter = 0;
    std::vector<Core::SemaphoreHandle> m_renderTargetAvailableSemaphores;
    std::vector<Core::SemaphoreHandle> m_renderFinishedSemaphores;
    Core::SemaphoreHandle m_frameTimelineSemaphore;

    // Shader table
    Core::KSharedPtr<ShadersDataTable> shaderDataTable;

    // Current draw info :
    Core::ImageHandle m_currentDepthTarget;
    Core::ImageHandle m_currentColorTarget;
};

//struct BufferResourceRef
//{
//    // ID (Or Hash ?) :
//
//
//
//    // offset of buffer to bind
//    uint32_t bufferOffset = 0;
//
//    // buffer range to bind (from offset)
//    uint32_t bufferRange = 0;
//
//    // Whole buffer size
//    uint32_t bufferSize = 0;
//};
//
//
//

END_NAMESPACE_3DRENDERER
