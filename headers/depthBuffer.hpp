#pragma once

#include <d3d11.h>
#include <wrl/client.h>
#include "common.hpp"

class DepthBuffer
{
public:
    DepthBuffer() = default;
    ~DepthBuffer() = default;

    void Initialize(ID3D11Device *device, UINT width, UINT height);

    ID3D11DepthStencilView *GetDepthStencilView() const;
    ID3D11ShaderResourceView *GetShaderResourceView() const;
    ID3D11DepthStencilState *GetDepthStencilState() const;

private:
    Microsoft::WRL::ComPtr<ID3D11Texture2D> texture;
    Microsoft::WRL::ComPtr<ID3D11DepthStencilView> depthStencilView;
    Microsoft::WRL::ComPtr<ID3D11DepthStencilState> depthStencilState;
    Microsoft::WRL::ComPtr<ID3D11ShaderResourceView> shaderResourceView;
};