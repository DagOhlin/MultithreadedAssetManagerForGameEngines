
struct PixelShaderInput
{
    float4 position : SV_POSITION;
    float4 worldPosition : WORLD_POSITION;
    float3 normal : NORMAL;
    float2 uv : UV;
    float3 cameraPosition : CAMERA_POSITION;
};

Texture2D tex : register(t0);
SamplerState mainSampler : register(s0);

float4 main(PixelShaderInput input) : SV_TARGET
{
    // float4 texCol = tex.Sample(mainSampler, float2(input.uv.x, 1 - input.uv.y));
    // return texCol;
    return float4(1, 1, 1, 1);
    //  return float4(abs(input.normal), 1);
    //  return float4(input.uv, 0, 1);
}
