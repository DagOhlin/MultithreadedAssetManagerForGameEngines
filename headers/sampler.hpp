#pragma once

#include <array>
#include <wrl/client.h>
#include <d3d11.h>

#include "common.hpp"

class Sampler
{
public:
    Sampler() = default;
    ~Sampler() = default;

    void Initialize(ID3D11Device *device, D3D11_TEXTURE_ADDRESS_MODE adressMode,
                    D3D11_FILTER filter = D3D11_FILTER_MIN_MAG_MIP_LINEAR,
                    D3D11_COMPARISON_FUNC compFunc = D3D11_COMPARISON_NEVER,
                    std::array<float, 4> borderColor = {0, 0, 0, 1});

    ID3D11SamplerState *GetSamplerState() const;

private:
    Microsoft::WRL::ComPtr<ID3D11SamplerState> sampler = nullptr;
};