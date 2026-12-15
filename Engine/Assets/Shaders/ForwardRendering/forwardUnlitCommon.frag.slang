import "../Definitions/globalLayoutDefinition";
import "../Definitions/ShaderDefinition";

struct FSInput
{
    float3 normal : NORMAL;
    float2 uv : TEXCOORD;
    float3 worldPos : WORLDPOS;
    float3 camPos : CAMPOS;
};

[Pass(COLOR_OPAQUE)]
[shader("fragment")]
float4 fsMain(FSInput input) : SV_Target
{
    float4 albedo = globalTextures.textures[pc.textureID].Sample(globalSamplers.samplers[pc.samplerID], input.uv);
    //float4 albedo = float4(input.normal, 1.f);
    return albedo;
}