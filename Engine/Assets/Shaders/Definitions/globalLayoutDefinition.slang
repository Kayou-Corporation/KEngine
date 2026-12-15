// globalLayoutDefinition.slang

module globalLayoutDefinition;

__exported import ResourceDefinition;


public struct Camera
{
    public float4x4 cameraVP;
    public float3 cameraPos;
};
public struct FrameData
{
    [BufferMemoryAccess(UPLOAD, ALWAYS_MAP)]
    public ConstantBuffer<Camera> camera;
};
[Scope(WORLD)]
public ParameterBlock<FrameData> frameData;

public struct ObjectTransform
{
    public float4x4 model;
    public float4x4 normalMatrix;
};

// Unbound DescriptorSet representing the list of all textures in use in the scene.
public struct TextureHeap
{
    public Texture2D textures[];
};
[Scope(CONTEXT)]
public ParameterBlock<TextureHeap> globalTextures;

// Unbound DescriptorSet representing the list of all samplers in use in the scene.
public struct SamplerHeap
{
    public SamplerState samplers[];
};
[Scope(CONTEXT)]
public ParameterBlock<SamplerHeap> globalSamplers;

// DescriptorSet representing the list of all positions of all objects in the scene.
public struct ModelHeap
{
    [BufferMemoryAccess(DYNAMIC, ALWAYS_MAP)]
    public StructuredBuffer<ObjectTransform> models;
};
[Scope(CONTEXT)]
public ParameterBlock<ModelHeap> globalModels;

// Index representing which position, texture & sampler to use for an object
public struct PushConstants
{
     public int textureID;
     public int modelID;
     public int samplerID;
};

[push_constant] [Scope(OBJECT)]
public PushConstants pc;

