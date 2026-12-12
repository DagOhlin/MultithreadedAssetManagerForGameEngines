#include "transform.hpp"

void Transform::Initialize(ID3D11Device *device)
{
    auto worldMatrix = this->GetWorldMatrix();
    this->worldMatrixBuffer.Initialize(device, sizeof(WorldMatrixContainer), &worldMatrix, D3D11_USAGE_DYNAMIC, D3D11_CPU_ACCESS_WRITE);
}

Transform::WorldMatrixContainer Transform::GetWorldMatrix()
{
    WorldMatrixContainer matrix{};

    // Create the scaling, rotation, and translation matrices
    DirectX::XMMATRIX scaleMatrix = DirectX::XMMatrixScalingFromVector(DirectX::XMVectorSet(1.0, 1.0, 1.0, 0.0));
    DirectX::XMMATRIX rotationMatrix = DirectX::XMMatrixRotationQuaternion(DirectX::XMVectorSet(0.0, 0.0, 0.0, 1.0));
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
