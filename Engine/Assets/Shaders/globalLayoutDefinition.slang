// globalLayoutDefinition.slang

[__AttributeUsage(_AttributeTargets.Var)]
struct ScopeAttribute
{
    int scope; // 0 = Context, 1 = World, 2 = Group, 3 = Object
};
#define CONTEXT 0
#define WORLD 1
#define GROUP 2
#define OBJECT 3

struct Camera
{
    float4x4 cameraVP;
    float3 cameraPos;
};

struct Light
{
    float3 pos;
    float3 dir;
    float intensity;
    int type;
};

struct FrameData
{
    ConstantBuffer<Camera> camera; // UniformBuffer
    StructuredBuffer<Light> lights; // SSBO (StorageBuffer)
};
[Scope(CONTEXT)]
ParameterBlock<FrameData> frameData;

struct Object
{
    float4x4 model;
    float4x4 normalMatrix;
};

//Set 1 --- DrawData ---
struct DrawData
{
    ConstantBuffer<Object> object;
    //ConstantBuffer<float4x4> model;        // UniformBuffer
    //ConstantBuffer<float4x4> normalMatrix; // UniformBuffer
    //Texture2D texture2D;
    //SamplerState sampler;
};
[Scope(CONTEXT)]
ParameterBlock<DrawData> drawData;

// Set 2 --- ParticleData ---
struct ParticleData
{
    StructuredBuffer<float4> positions;
};
[Scope(WORLD)]
ParameterBlock<ParticleData> particleData;

struct TextureHeap
{
    Texture2D textures[];
};
[Scope(CONTEXT)]
ParameterBlock<TextureHeap> globalTextures;

struct SamplerHeap
{
    SamplerState samplers[];
};
[Scope(CONTEXT)]
ParameterBlock<SamplerHeap> globalSamplers;

struct ModelHeap
{
    StructuredBuffer<Object> models;
};
[Scope(CONTEXT)]
ParameterBlock<ModelHeap> globalModels;


struct PushConstants
{
     int textureID;
     int modelID;
     int samplerID;
};

[push_constant] [Scope(OBJECT)]
PushConstants pc;

