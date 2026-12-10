#include "sampler.hpp"

#include <format>

void Sampler::Initialize(ID3D11Device *device, D3D11_TEXTURE_ADDRESS_MODE adressMode, D3D11_FILTER filter, D3D11_COMPARISON_FUNC compFunc, std::array<float, 4> borderColor)
{
    D3D11_SAMPLER_DESC samplerDesc{};
    samplerDesc.Filter = filter;
    samplerDesc.AddressU = adressMode;
    samplerDesc.AddressV = adressMode;
    samplerDesc.AddressW = adressMode;
    samplerDesc.MipLODBias = 0;
    samplerDesc.MaxAnisotropy = 1;
    samplerDesc.ComparisonFunc = compFunc;
    samplerDesc.MinLOD = 0;
    samplerDesc.MaxLOD = D3D11_FLOAT32_MAX;

    samplerDesc.BorderColor[0] = borderColor[0];
    samplerDesc.BorderColor[1] = borderColor[1];
    samplerDesc.BorderColor[2] = borderColor[2];
    samplerDesc.BorderColor[3] = borderColor[3];

    HRESULT hr = device->CreateSamplerState(&samplerDesc, &sampler);

    if (FAILED(hr))
    {
        throw std::runtime_error(std::format("Failed to create the sampler state, HRESULT: 0x{:08X}", static_cast<unsigned long>(hr)).c_str());
    }
}

ID3D11SamplerState *Sampler::GetSamplerState() const
{
    return this->sampler.Get();
}
