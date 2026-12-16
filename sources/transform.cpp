#include "transform.hpp"

#include <chrono>

void Transform::Initialize(ID3D11Device *device)
{
    auto worldMatrix = this->GetWorldMatrix();
    this->worldMatrixBuffer.Initialize(device, sizeof(WorldMatrixContainer), &worldMatrix, D3D11_USAGE_DYNAMIC, D3D11_CPU_ACCESS_WRITE);
}

void Transform::Update(ID3D11DeviceContext *context)
{
    auto worldMatrix = this->GetWorldMatrix();
    this->worldMatrixBuffer.UpdateBuffer(context, &worldMatrix);
}

Transform::WorldMatrixContainer Transform::GetWorldMatrix()
{
    WorldMatrixContainer matrix{};

    // Create the scaling, rotation, and translation matrices
    static float rotation = 0;
    DirectX::XMMATRIX scaleMatrix = DirectX::XMMatrixScalingFromVector(DirectX::XMVectorSet(2.0, 2.0, 2.0, 0.0));
    DirectX::XMMATRIX rotationMatrix = DirectX::XMMatrixRotationQuaternion(DirectX::XMQuaternionRotationRollPitchYaw(0, rotation += 0.01f, 0));
    // DirectX::XMMATRIX rotationMatrix = DirectX::XMMatrixRotationQuaternion(DirectX::XMVectorSet(0, -1, 0, 0));
    DirectX::XMMATRIX translationMatrix = DirectX::XMMatrixTranslationFromVector(DirectX::XMVectorSet(0.0, 0.0, 0.0, 0.0));

    // Combine the matrices to create the world matrix (scale * rotation * translation)
    DirectX::XMMATRIX worldMatrix = scaleMatrix * rotationMatrix * translationMatrix;

    DirectX::XMMATRIX worldMatrixInversedTransposed = DirectX::XMMatrixInverse(nullptr, worldMatrix);
    worldMatrixInversedTransposed = DirectX::XMMatrixTranspose(worldMatrixInversedTransposed);

    DirectX::XMStoreFloat4x4(&matrix.worldMatrix, worldMatrix);
    DirectX::XMStoreFloat4x4(&matrix.worldMatrixInversedTransposed, worldMatrixInversedTransposed);

    return matrix;
}

ConstantBuffer &Transform::GetWorldMatrixBuffer()
{
    return this->worldMatrixBuffer;
}
