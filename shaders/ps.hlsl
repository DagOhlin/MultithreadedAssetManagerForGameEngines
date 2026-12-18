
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

static const float3 lightVector = float3(0.0, 10.0, 10.0);

float4 main(PixelShaderInput input) : SV_TARGET
{
    // return float4(1, 1, 1, 1); // white
    //  return float4(abs(input.normal), 1); // normals
    //  return float4(input.uv, 0, 1); // uvs

    // Phong lighting without specular
    float3 N = normalize(input.normal);
    float3 L = normalize(lightVector);
    float3 R = reflect(-L, N);
    float3 diffuse = max(dot(N, L), 0.0025);

    float intensity = 10; // temp idk
    float3 color = tex.Sample(mainSampler, float2(input.uv.x, 1 - input.uv.y)).rgb * intensity;
    return float4(min(0.1 + diffuse, 1.0) * color.rgb, 1.0);
}
