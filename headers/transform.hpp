#pragma once

#include <DirectXMath.h>
#include <d3d11.h>

#include "constantBuffer.hpp"
#include "vector3.hpp"

class Transform
{
public:
    Transform() = default;
    ~Transform() = default;

    void Initialize(ID3D11Device *device);
    void Update(ID3D11DeviceContext *context);

    struct alignas(16) WorldMatrixContainer
    {
        DirectX::XMFLOAT4X4 worldMatrix;
        DirectX::XMFLOAT4X4 worldMatrixInversedTransposed;
    };

    WorldMatrixContainer GetWorldMatrix();
    ConstantBuffer &GetWorldMatrixBuffer();

    Vector3 position;
    Vector3 rotation;
    Vector3 scale;

private:
    ConstantBuffer worldMatrixBuffer;
};