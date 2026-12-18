#pragma once

#include <DirectXMath.h>
#include "transform.hpp"

class Camera
{
public:
    Camera() = default;
    ~Camera() = default;

    struct alignas(16) CameraMatrixContainer
    {
        DirectX::XMFLOAT4X4 viewProjectionMatrix;
        DirectX::XMVECTOR cameraPosition;
    };

    CameraMatrixContainer GetCameraMatrix();

    Transform transform;
};
