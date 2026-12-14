#pragma once

#include <d3d11.h>
#include <wrl\client.h>

#include "common.hpp"

class IndexBuffer
{
public:
    IndexBuffer() = default;
    ~IndexBuffer() = default;

    void Initialize(ID3D11Device *device, size_t indexCount, uint32_t *indexData);

    size_t GetIndexCount() const;
    ID3D11Buffer *GetBuffer() const;

private:
    Microsoft::WRL::ComPtr<ID3D11Buffer> buffer;
    size_t indexCount = 0;
};