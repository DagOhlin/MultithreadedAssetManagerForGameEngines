#pragma once

#include <d3d11.h>
#include <wrl/client.h>

#include "common.hpp"


struct GETextureHeader   // for the .getex file
{
    uint32_t width;
    uint32_t height;
};

struct Texture
{
public:
    Texture() = default;
    ~Texture() = default;

    // Sets member variables and then calls the other Intialize() function
    void Initialize(ID3D11Device *device, unsigned char *data, unsigned int width, unsigned int height);

    // Intializes using the member variables
    void Initialize(ID3D11Device *device);

    // Sets member variables
    void SetValues(unsigned char *data, unsigned int width, unsigned int height);

    ID3D11ShaderResourceView *GetShaderResourceView();

    std::vector<unsigned char> textureData;
    unsigned int width, height;

private:
    Microsoft::WRL::ComPtr<ID3D11ShaderResourceView> shaderResourceView;
};
