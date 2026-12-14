#pragma once

#include <d3d11.h>
#include <wrl/client.h>
#include "common.hpp"

class ConstantBuffer
{
public:
    ConstantBuffer() = default;
    ~ConstantBuffer() = default;

    void Initialize(ID3D11Device *device, size_t byteSize, void *initialData, D3D11_USAGE usage, UINT cpuAccess);
    void UpdateBuffer(ID3D11DeviceContext *context, void *data);

    size_t GetSize() const;
    ID3D11Buffer *GetBuffer() const;

private:
    Microsoft::WRL::ComPtr<ID3D11Buffer> buffer;
    size_t bufferSize = 0;
};
