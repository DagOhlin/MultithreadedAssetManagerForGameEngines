#include "texture.hpp"

#include <d3d11.h>
#include <DirectXCollision.h>
#include <WICTextureLoader.h>

void Texture::Initialize(ID3D11Device *device)
{
    if (this->width == 0 || this->height == 0)
        throw std::runtime_error("You need to set the values first!");

    D3D11_TEXTURE2D_DESC textureDesc = {};
    textureDesc.Format = DXGI_FORMAT_R8G8B8A8_UNORM;
    textureDesc.BindFlags = D3D11_BIND_SHADER_RESOURCE;
    textureDesc.Width = this->width;
    textureDesc.Height = this->height;
    textureDesc.MipLevels = 1;
    textureDesc.ArraySize = 1;
    textureDesc.SampleDesc = {1, 0};
    textureDesc.Usage = D3D11_USAGE_IMMUTABLE;
    textureDesc.CPUAccessFlags = 0;
    textureDesc.MiscFlags = 0;

    D3D11_SUBRESOURCE_DATA texData = {};
    texData.pSysMem = this->textureData.data();
    texData.SysMemPitch = this->width * 4; // It has to be 4
    texData.SysMemSlicePitch = 0;

    Microsoft::WRL::ComPtr<ID3D11Texture2D> texture;
    HRESULT hr = device->CreateTexture2D(&textureDesc, &texData, texture.GetAddressOf());

    if (FAILED(hr))
        throw std::runtime_error("Failed to create Texture2D");

    HRESULT hr2 = device->CreateShaderResourceView(texture.Get(), nullptr, &this->shaderResourceView);

    if (FAILED(hr2))
        throw std::runtime_error("Failed to create Shader Resource View");

    texture->Release();
}

void Texture::Initialize(ID3D11Device *device, unsigned char *data, unsigned int width, unsigned int height)
{
    this->SetValues(data, width, height);
    this->Initialize(device);
}

void Texture::SetValues(unsigned char *data, unsigned int width, unsigned int height)
{
    this->width = width;
    this->height = height;
    std::copy(data, data + width * height * 4, std::back_inserter(this->textureData));
}

ID3D11ShaderResourceView *Texture::GetShaderResourceView()
{
    return this->shaderResourceView.Get();
}