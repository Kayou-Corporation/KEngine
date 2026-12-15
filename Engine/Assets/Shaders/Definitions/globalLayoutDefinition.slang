// globalLayoutDefinition.slang

module globalLayoutDefinition;

__exported import ResourceDefinition;


struct Camera
{
    float4x4 cameraVP;
    float3 cameraPos;
};
struct FrameData
{
    [BufferMemoryAccess(UPLOAD, ALWAYS_MAP)]
    ConstantBuffer<Camera> camera;
};
[Scope(WORLD)]
ParameterBlock<FrameData> frameData;

struct ObjectTransform
{
    float4x4 model;
    float4x4 normalMatrix;
};

// Unbound DescriptorSet representing the list of all textures in use in the scene.
struct TextureHeap
{
    Texture2D textures[];
};
[Scope(CONTEXT)]
ParameterBlock<TextureHeap> globalTextures;

// Unbound DescriptorSet representing the list of all samplers in use in the scene.
struct SamplerHeap
{
    SamplerState samplers[];
};
[Scope(CONTEXT)]
ParameterBlock<SamplerHeap> globalSamplers;

// DescriptorSet representing the list of all positions of all objects in the scene.
struct ModelHeap
{
    [BufferMemoryAccess(DYNAMIC, ALWAYS_MAP)]
    StructuredBuffer<ObjectTransform> models;
};
[Scope(CONTEXT)]
ParameterBlock<ModelHeap> globalModels;

// Index representing which position, texture & sampler to use for an object
struct PushConstants
{
     int textureID;
     int modelID;
     int samplerID;
};

[push_constant] [Scope(OBJECT)]
PushConstants pc;

