#pragma once

#include <d3d11.h>
#include <wrl/client.h>

#include "common.hpp"

struct GETextureHeader // for the .getex file
{
    uint32_t width;
    uint32_t height;
};

struct TextureData
{
    std::vector<unsigned char> textureData;
    unsigned int width, height;
};

struct Texture
{
public:
    Texture() = default;
    ~Texture() = default;

    // Intializes using the member variables
    void Initialize(ID3D11Device *device);

    ID3D11ShaderResourceView *GetShaderResourceView();

    void *textureData;
    unsigned int width, height;

private:
    Microsoft::WRL::ComPtr<ID3D11ShaderResourceView> shaderResourceView;
};
