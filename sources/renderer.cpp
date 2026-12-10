#include "renderer.hpp"

#include <format>

void Renderer::Initialize(const Window &window)
{
    CreateDeviceAndSwapchain(window);
    CreateRenderTarget();
    // CreateDepthBuffer(window);
    // CreateInputLayout();
    // CreateRasterizerState();
    // LoadShaders();
}

void Renderer::Shutdown()
{
    // ComPtrs delete themselves when going out of scope
}

void Renderer::Render()
{
    // Sets rendertarget and clears it

    const float clearColor[4] = {0, .5, .5, 1};
    ID3D11RenderTargetView *rtv = this->renderTargetView.Get();
    this->immediateContext->OMSetRenderTargets(1, &rtv, nullptr);
    this->immediateContext->ClearRenderTargetView(rtv, clearColor);
}

void Renderer::Present()
{
    this->swapChain->Present(1, 0);
}

void Renderer::CreateDeviceAndSwapchain(const Window &window)
{
    DXGI_SWAP_CHAIN_DESC swapChainDesc;
    ZeroMemory(&swapChainDesc, sizeof(swapChainDesc));

    swapChainDesc.BufferCount = 2;
    swapChainDesc.BufferDesc.Width = 0;
    swapChainDesc.BufferDesc.Height = 0;
    swapChainDesc.BufferDesc.Format = DXGI_FORMAT_R8G8B8A8_UNORM;
    swapChainDesc.BufferDesc.RefreshRate.Numerator = 0;
    swapChainDesc.BufferDesc.RefreshRate.Denominator = 1;
    swapChainDesc.SampleDesc.Count = 1;
    swapChainDesc.SampleDesc.Quality = 0;
    swapChainDesc.BufferUsage = DXGI_USAGE_RENDER_TARGET_OUTPUT;
    swapChainDesc.OutputWindow = window.GetHWND();
    swapChainDesc.Windowed = TRUE;
    swapChainDesc.SwapEffect = DXGI_SWAP_EFFECT_DISCARD;
    swapChainDesc.Flags = 0;

    UINT deviceFlags = 0;
    // deviceFlags |= D3D11_CREATE_DEVICE_DEBUG; // Uncomment to enable device debug

    HRESULT hr = D3D11CreateDeviceAndSwapChain(
        nullptr, D3D_DRIVER_TYPE_HARDWARE, nullptr, deviceFlags, nullptr, 0, D3D11_SDK_VERSION, &swapChainDesc,
        this->swapChain.GetAddressOf(), this->device.GetAddressOf(), nullptr, this->immediateContext.GetAddressOf());

    if (FAILED(hr))
    {
        throw std::runtime_error("Failed to create device and swapchain, Error: " + hr);
    }
}

void Renderer::CreateRenderTarget()
{
    ID3D11Texture2D *backBuffer;
    HRESULT hr = this->swapChain->GetBuffer(0, IID_PPV_ARGS(&backBuffer));
    if (FAILED(hr))
    {
        throw std::runtime_error("Failed to get backbuffer!");
    }

    HRESULT hr2 = this->device->CreateRenderTargetView(backBuffer, nullptr, &this->renderTargetView);
    if (FAILED(hr2))
    {
        throw std::runtime_error(std::format("Error creating render target view, HRESULT: 0x{:08X}", static_cast<unsigned long>(hr2)).c_str());
    }

    backBuffer->Release();
}

void Renderer::CreateDepthBuffer(const Window &window)
{
    uint32_t width, height;
    window.GetWindowSize(width, height);
    this->depthBuffer.Initialize(this->device.Get(), width, height);
}

void Renderer::CreateInputLayout()
{
    this->inputLayout.PrepareInputLayout(3);

    this->inputLayout.AddInputElement("POSITION", DXGI_FORMAT_R32G32B32_FLOAT);
    this->inputLayout.AddInputElement("NORMAL", DXGI_FORMAT_R32G32B32_FLOAT);
    this->inputLayout.AddInputElement("UV", DXGI_FORMAT_R32G32_FLOAT);

    auto vsShader = this->vertexShader.GetShaderByteCode();
    this->inputLayout.FinalizeInputLayout(this->device.Get(), vsShader.c_str(), vsShader.length());
}

void Renderer::CreateSampler()
{
    this->sampler.Initialize(this->device.Get(), D3D11_TEXTURE_ADDRESS_WRAP);
}

void Renderer::CreateRasterizerState()
{
    D3D11_RASTERIZER_DESC rastDesc;
    ZeroMemory(&rastDesc, sizeof(rastDesc));
    rastDesc.CullMode = D3D11_CULL_BACK;
    rastDesc.DepthClipEnable = TRUE;
    rastDesc.FillMode = D3D11_FILL_SOLID;
    this->rasterizer.Initialize(this->device.Get(), &rastDesc);
}

void Renderer::LoadShaders()
{
    this->vertexShader.Initialize(this->device.Get(), ShaderType::VERTEX_SHADER, "vs.cso");
    this->pixelShader.Initialize(this->device.Get(), ShaderType::PIXEL_SHADER, "ps.cso");
}
