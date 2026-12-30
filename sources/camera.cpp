#include "camera.hpp"

void Camera::InitializeBuffer(ID3D11Device *device)
{
    this->cameraBuffer.Initialize(device, sizeof(this->cameraMatrices), &this->cameraMatrices, D3D11_USAGE_DYNAMIC, D3D11_CPU_ACCESS_WRITE);
}

void Camera::UpdateBuffer(ID3D11DeviceContext *context)
{
    this->cameraBuffer.UpdateBuffer(context, &this->cameraMatrices);
}

Camera::CameraMatrixContainer Camera::GetCameraMatrix()
{
    CameraMatrixContainer data{};

    data.cameraPosition = DirectX::XMVectorSet(this->transform.position.x, this->transform.position.y, this->transform.position.z, 1.0f);
    DirectX::XMVECTOR globalRotation = DirectX::XMQuaternionRotationRollPitchYaw(
        DirectX::XMConvertToRadians(this->transform.rotation.x),
        DirectX::XMConvertToRadians(this->transform.rotation.y),
        DirectX::XMConvertToRadians(this->transform.rotation.z));

    DirectX::XMVECTOR focusPos = DirectX::XMVectorAdd(
        data.cameraPosition, DirectX::XMVector3Rotate(DirectX::XMVectorSet(0, 0, 1, 0), globalRotation));
    DirectX::XMVECTOR upDir = DirectX::XMVector3Rotate(DirectX::XMVectorSet(0, 1, 0, 0), globalRotation);
    DirectX::XMMATRIX viewMatrix = DirectX::XMMatrixLookAtLH(data.cameraPosition, focusPos, upDir);

    DirectX::XMMATRIX projMatrix = DirectX::XMMatrixPerspectiveFovLH(
        DirectX::XMConvertToRadians(60.0), 16.0 / 9.0, 0.1, 1000);
    DirectX::XMMATRIX viewProjMatrix = viewMatrix * projMatrix;
    DirectX::XMStoreFloat4x4(&data.viewProjectionMatrix, viewProjMatrix);

    return data;
}

DirectX::BoundingFrustum Camera::GetCameraFrustum()
{
    DirectX::XMMATRIX projMatrix = DirectX::XMMatrixPerspectiveFovLH(
        DirectX::XMConvertToRadians(60.0), 16.0 / 9.0, 0.1, 1000);

    DirectX::XMMATRIX rotationMatrix = DirectX::XMMatrixRotationQuaternion(DirectX::XMQuaternionRotationRollPitchYaw(
        DirectX::XMConvertToRadians(this->transform.rotation.x),
        DirectX::XMConvertToRadians(this->transform.rotation.y),
        DirectX::XMConvertToRadians(this->transform.rotation.z)));
    DirectX::XMMATRIX translationMatrix = DirectX::XMMatrixTranslationFromVector(DirectX::XMVectorSet(this->transform.position.x, this->transform.position.y, this->transform.position.z, 0.0));

    // Combine the matrices to create the world matrix (scale * rotation * translation) (no scale for camera)
    DirectX::XMMATRIX worldMatrix = rotationMatrix * translationMatrix;

    DirectX::BoundingFrustum frustum;
    DirectX::BoundingFrustum::CreateFromMatrix(frustum, projMatrix);
    frustum.Transform(frustum, worldMatrix);

    return frustum;
}
