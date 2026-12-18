#pragma once

#include <DirectXMath.h>
#include "transform.hpp"

class Camera
{
public:
    Camera() = default;
    ~Camera() = default;

    void InitializeBuffer(ID3D11Device* device);
    void UpdateBuffer(ID3D11DeviceContext* context);

    struct alignas(16) CameraMatrixContainer
    {
        DirectX::XMFLOAT4X4 viewProjectionMatrix;
        DirectX::XMVECTOR cameraPosition;
    };

    CameraMatrixContainer GetCameraMatrix();
    Transform transform;

private:
    ConstantBuffer cameraBuffer;
    CameraMatrixContainer cameraMatrices;

    Vector3 oldPosition;
    Vector3 oldRotation;
};
