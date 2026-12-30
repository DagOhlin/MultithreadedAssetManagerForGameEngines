#include "transform.hpp"

#include <chrono>

void Transform::InitializeBuffer(ID3D11Device *device)
{
    auto worldMatrix = this->GetWorldMatrix();
    this->worldMatrixBuffer.Initialize(device, sizeof(WorldMatrixContainer), &worldMatrix, D3D11_USAGE_DYNAMIC, D3D11_CPU_ACCESS_WRITE);
}

void Transform::UpdateBuffer(ID3D11DeviceContext *context)
{
    auto worldMatrix = this->GetWorldMatrix();
    this->worldMatrixBuffer.UpdateBuffer(context, &worldMatrix);
}

Transform::WorldMatrixContainer Transform::GetWorldMatrix()
{
    // If nothing changed, then return cached matrices
    if (this->position == this->oldPosition &&
        this->rotation == this->oldRotation &&
        this->scale == this->oldScale)
    {
        return this->matrices;
    }

    this->oldPosition = this->position;
    this->oldRotation = this->rotation;
    this->oldScale = this->scale;
    this->matrices = WorldMatrixContainer{};

    // Create the scaling, rotation, and translation matrices
    static float rotation = 0;
    DirectX::XMMATRIX scaleMatrix = DirectX::XMMatrixScalingFromVector(DirectX::XMVectorSet(this->scale.x, this->scale.y, this->scale.z, 0.0));
    DirectX::XMMATRIX rotationMatrix = DirectX::XMMatrixRotationQuaternion(DirectX::XMQuaternionRotationRollPitchYaw(DirectX::XMConvertToRadians(this->rotation.x),
                                                                                                                     DirectX::XMConvertToRadians(this->rotation.y),
                                                                                                                     DirectX::XMConvertToRadians(this->rotation.z)));
    DirectX::XMMATRIX translationMatrix = DirectX::XMMatrixTranslationFromVector(DirectX::XMVectorSet(this->position.x, this->position.y, this->position.z, 0.0));

    // Combine the matrices to create the world matrix (scale * rotation * translation)
    DirectX::XMMATRIX worldMatrix = scaleMatrix * rotationMatrix * translationMatrix;

    DirectX::XMMATRIX worldMatrixInversedTransposed = DirectX::XMMatrixInverse(nullptr, worldMatrix);
    worldMatrixInversedTransposed = DirectX::XMMatrixTranspose(worldMatrixInversedTransposed);

    DirectX::XMStoreFloat4x4(&this->matrices.worldMatrix, worldMatrix);
    DirectX::XMStoreFloat4x4(&this->matrices.worldMatrixInversedTransposed, worldMatrixInversedTransposed);

    return this->matrices;
}

ConstantBuffer &Transform::GetWorldMatrixBuffer()
{
    return this->worldMatrixBuffer;
}
