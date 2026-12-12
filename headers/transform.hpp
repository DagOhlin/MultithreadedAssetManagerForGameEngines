#pragma once

#include <DirectXMath.h>
#include <d3d11.h>

#include "constantBuffer.hpp"

class Transform
{
public:
    Transform() = default;
    ~Transform() = default;

    void Initialize(ID3D11Device *device);

    struct alignas(16) WorldMatrixContainer
    {
        DirectX::XMFLOAT4X4 worldMatrix;
        DirectX::XMFLOAT4X4 worldMatrixInversedTransposed;
    };

    WorldMatrixContainer GetWorldMatrix();
    ConstantBuffer &GetWorldMatrixBuffer();

private:
    ConstantBuffer worldMatrixBuffer;
};