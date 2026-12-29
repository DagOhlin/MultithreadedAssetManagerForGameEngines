#pragma once

#include <DirectXMath.h>
#include <d3d11.h>
#include <DirectXCollision.h>
#include "transform.hpp"

class Camera
{
public:
    Camera() = default;
    ~Camera() = default;

    void InitializeBuffer(ID3D11Device *device);
    void UpdateBuffer(ID3D11DeviceContext *context);

    struct alignas(16) CameraMatrixContainer
    {
        DirectX::XMFLOAT4X4 viewProjectionMatrix;
        DirectX::XMVECTOR cameraPosition;
    };

    CameraMatrixContainer GetCameraMatrix();
    DirectX::BoundingFrustum GetCameraFrustum();
    Transform transform;

private:
    ConstantBuffer cameraBuffer;
    CameraMatrixContainer cameraMatrices;

    Vector3 oldPosition;
    Vector3 oldRotation;
};
