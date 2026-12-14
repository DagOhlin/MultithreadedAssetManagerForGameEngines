#pragma once

#include <d3d11.h>
#include <wrl/client.h>
#include <string>
#include "common.hpp"

enum class ShaderType
{
    VERTEX_SHADER,
    HULL_SHADER,
    DOMAIN_SHADER,
    GEOMETRY_SHADER,
    PIXEL_SHADER,
    COMPUTE_SHADER
};

class Shader
{
private:
    ShaderType type;

    union
    {
        ID3D11VertexShader *vertex = nullptr;
        ID3D11HullShader *hull;
        ID3D11DomainShader *domain;
        ID3D11GeometryShader *geometry;
        ID3D11PixelShader *pixel;
        ID3D11ComputeShader *compute;
    } shader;

    Microsoft::WRL::ComPtr<ID3DBlob> shaderBlob = nullptr;

    std::string shaderByteCode;

public:
    Shader();
    ~Shader() = default;

    void Initialize(ID3D11Device *device, ShaderType shaderType, const std::string path);
    void Shutdown();
    void BindShader(ID3D11DeviceContext *context) const;

    const void *GetShaderByteData() const;
    size_t GetShaderByteSize() const;
    std::string &GetShaderByteCode();
    void *GetShader();
};