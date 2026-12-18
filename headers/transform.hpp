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

    void InitializeBuffer(ID3D11Device *device);
    void UpdateBuffer(ID3D11DeviceContext *context);

    struct alignas(16) WorldMatrixContainer
    {
        DirectX::XMFLOAT4X4 worldMatrix;
        DirectX::XMFLOAT4X4 worldMatrixInversedTransposed;
    };

    WorldMatrixContainer GetWorldMatrix();
    ConstantBuffer &GetWorldMatrixBuffer();

    Vector3 position = {0, 0, 0};
    Vector3 rotation = {0, 0, 0};
    Vector3 scale = {1, 1, 1};

private:
    WorldMatrixContainer matrices;
    ConstantBuffer worldMatrixBuffer;

    Vector3 oldPosition = {-1, 0, 0}; //-1 is to force matrix to get updated on the first GetWorldMatrix()
    Vector3 oldRotation = {0, 0, 0};
    Vector3 oldScale = {1, 1, 1};
};