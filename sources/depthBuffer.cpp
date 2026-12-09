#include "depthBuffer.hpp"
#include <format>

void DepthBuffer::Initialize(ID3D11Device *device, UINT width, UINT height)
{
    // Checks
    if (this->texture.Get())
        this->texture.Reset();
    if (this->shaderResourceView.Get())
        this->shaderResourceView.Reset();
    if (this->depthStencilView.Get())
        this->depthStencilView.Reset();
    if (this->depthStencilState.Get())
        this->depthStencilState.Reset();

    // Depth stencil state
    D3D11_DEPTH_STENCIL_DESC depthStencilDesc;
    depthStencilDesc.DepthEnable = true;
    depthStencilDesc.DepthWriteMask = D3D11_DEPTH_WRITE_MASK_ALL;
    depthStencilDesc.DepthFunc = D3D11_COMPARISON_LESS_EQUAL;
    depthStencilDesc.StencilEnable = false;
    depthStencilDesc.StencilReadMask = 0;
    depthStencilDesc.StencilWriteMask = 0;

    HRESULT hr0 = device->CreateDepthStencilState(&depthStencilDesc, this->depthStencilState.GetAddressOf());
    if (FAILED(hr0))
    {
        throw std::runtime_error(std::format("Failed to create Depth Stencil State, HRESULT: 0x{:08X}", static_cast<unsigned long>(hr0)).c_str());
    }

    // Depth texture
    D3D11_TEXTURE2D_DESC textureDesc;
    textureDesc.Width = width;
    textureDesc.Height = height;
    textureDesc.MipLevels = 1;
    textureDesc.ArraySize = 1;
    textureDesc.Format = DXGI_FORMAT_R24G8_TYPELESS;
    textureDesc.SampleDesc.Count = 1;
    textureDesc.SampleDesc.Quality = 0;
    textureDesc.Usage = D3D11_USAGE_DEFAULT;
    textureDesc.BindFlags = D3D11_BIND_DEPTH_STENCIL | D3D11_BIND_SHADER_RESOURCE;
    textureDesc.CPUAccessFlags = 0;
    textureDesc.MiscFlags = 0;

    HRESULT hr1 = device->CreateTexture2D(&textureDesc, nullptr, this->texture.GetAddressOf());
    if (FAILED(hr1))
    {
        throw std::runtime_error(
            std::format("Failed to create Depth Stencil Texture, HRESULT: 0x{:08X}", static_cast<unsigned long>(hr1))
                .c_str());
    }

    // Depth stencil view
    D3D11_DEPTH_STENCIL_VIEW_DESC depthStencilViewDesc{};
    depthStencilViewDesc.Format = DXGI_FORMAT_D24_UNORM_S8_UINT;
    depthStencilViewDesc.ViewDimension = D3D11_DSV_DIMENSION_TEXTURE2D;

    HRESULT hr = device->CreateDepthStencilView(this->texture.Get(), &depthStencilViewDesc,
                                                this->depthStencilView.GetAddressOf());
    if (FAILED(hr))
    {
        throw std::runtime_error(std::format("Error creating Depth Stencil, HRESULT: 0x{:08X}", static_cast<unsigned long>(hr)).c_str());
    }

    // Shader resource view
    D3D11_SHADER_RESOURCE_VIEW_DESC srvDesc{};
    srvDesc.Format = DXGI_FORMAT_R24_UNORM_X8_TYPELESS;
    srvDesc.ViewDimension = D3D11_SRV_DIMENSION_TEXTURE2D;
    srvDesc.Texture2D.MostDetailedMip = 0;
    srvDesc.Texture2D.MipLevels = 1;

    hr = device->CreateShaderResourceView(this->texture.Get(), &srvDesc, this->shaderResourceView.GetAddressOf());
    if (FAILED(hr))
    {
        throw std::runtime_error(std::format("Error creating srv, HRESULT: 0x{:08X}", static_cast<unsigned long>(hr)).c_str());
    }
}

ID3D11DepthStencilView *DepthBuffer::GetDepthStencilView() const
{
    return this->depthStencilView.Get();
}

ID3D11ShaderResourceView *DepthBuffer::GetShaderResourceView() const
{
    return this->shaderResourceView.Get();
}

ID3D11DepthStencilState *DepthBuffer::GetDepthStencilState() const
{
    return this->depthStencilState.Get();
}
