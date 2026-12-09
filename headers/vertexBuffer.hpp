#pragma once

#include <d3d11.h>
#include <wrl/client.h>

class VertexBuffer
{
public:
    VertexBuffer() = default;
    ~VertexBuffer() = default;

    void Initialize(ID3D11Device *device, UINT sizeOfVertex, UINT vertexCount, void *vertexData, bool willUpdate = false);
    void Update(ID3D11DeviceContext *context, void *vertexData);

    UINT GetVertexCount() const;
    UINT GetVertexSize() const;
    ID3D11Buffer *GetBuffer() const;

private:
    Microsoft::WRL::ComPtr<ID3D11Buffer> buffer = nullptr;
    UINT vertexCount = 0;
    UINT vertexSize = 0;
};
