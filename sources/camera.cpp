#include "camera.hpp"

Camera::CameraMatrixContainer Camera::GetCameraMatrix()
{
    CameraMatrixContainer matrix{};

    matrix.cameraPosition = DirectX::XMVectorSet(0, 0, -10, 1.0f);
    DirectX::XMVECTOR globalRotation = DirectX::XMVectorSet(0, 0, 0, 1.0f);

    DirectX::XMVECTOR focusPos = DirectX::XMVectorAdd(
        matrix.cameraPosition, DirectX::XMVector3Rotate(DirectX::XMVectorSet(0, 0, 1, 0), globalRotation));
    DirectX::XMVECTOR upDir = DirectX::XMVector3Rotate(DirectX::XMVectorSet(0, 1, 0, 0), globalRotation);
    DirectX::XMMATRIX viewMatrix = DirectX::XMMatrixLookAtLH(matrix.cameraPosition, focusPos, upDir);

    DirectX::XMMATRIX projMatrix = DirectX::XMMatrixPerspectiveFovLH(
        DirectX::XMConvertToRadians(80.0), 16.0 / 9.0, 0.1, 1000);
    DirectX::XMMATRIX viewProjMatrix = viewMatrix * projMatrix;
    DirectX::XMStoreFloat4x4(&matrix.viewProjectionMatrix, viewProjMatrix);

    return matrix;
}