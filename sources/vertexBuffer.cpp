#include "vertexBuffer.hpp"

#include <format>

void VertexBuffer::Initialize(ID3D11Device *device, UINT sizeOfVertex, UINT vertexCount, void *vertexData, bool willUpdate)
{
    D3D11_BUFFER_DESC bufferDesc;
    bufferDesc.ByteWidth = sizeOfVertex * vertexCount;
    bufferDesc.Usage = willUpdate ? D3D11_USAGE_DYNAMIC : D3D11_USAGE_IMMUTABLE;
    bufferDesc.BindFlags = D3D11_BIND_VERTEX_BUFFER;
    bufferDesc.CPUAccessFlags = willUpdate ? D3D11_CPU_ACCESS_WRITE : 0;
    bufferDesc.MiscFlags = 0;
    bufferDesc.StructureByteStride = 0;

    D3D11_SUBRESOURCE_DATA data;
    data.pSysMem = vertexData;
    data.SysMemPitch = 0;
    data.SysMemSlicePitch = 0;

    HRESULT hr = device->CreateBuffer(&bufferDesc, &data, this->buffer.GetAddressOf());
    if (FAILED(hr))
    {
        throw std::runtime_error(std::format("Failed to create vertex buffer, HRESULT: 0x{:08X}", static_cast<unsigned long>(hr)).c_str());
    }

    this->vertexSize = sizeOfVertex;
    this->vertexCount = vertexCount;
}

void VertexBuffer::Update(ID3D11DeviceContext *context, void *vertexData)
{
    D3D11_MAPPED_SUBRESOURCE mappedResource;

    // Turn off GPU access
    HRESULT hr = context->Map(this->buffer.Get(), 0, D3D11_MAP_WRITE_DISCARD, 0, &mappedResource);
    if (FAILED(hr))
    {
        throw std::runtime_error(std::format("Failed to map, error: 0x{:08X}", static_cast<unsigned long>(hr)).c_str());
    }

    memcpy(mappedResource.pData, vertexData, this->vertexCount * this->vertexSize);

    context->Unmap(this->buffer.Get(), 0);
    // Turn on GPU access
}

UINT VertexBuffer::GetVertexCount() const
{
    return this->vertexCount;
}

UINT VertexBuffer::GetVertexSize() const
{
    return this->vertexSize;
}

ID3D11Buffer *VertexBuffer::GetBuffer() const
{
    return this->buffer.Get();
}
