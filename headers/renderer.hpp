#pragma once

#include "common.hpp"
#include "window.hpp"
#include <wrl/client.h>

class Renderer
{
public:
    Renderer() = default;
    ~Renderer() = default;

    void Initialize(const Window &window);
    void Shutdown();

    void Render();
    void Present();

private:
    Microsoft::WRL::ComPtr<ID3D11Device> device;
    Microsoft::WRL::ComPtr<ID3D11DeviceContext> immediateContext;
    Microsoft::WRL::ComPtr<IDXGISwapChain> swapChain;
    Microsoft::WRL::ComPtr<ID3D11RenderTargetView> renderTargetView;

    void CreateDeviceAndSwapchain(const Window &window);
    void CreateRenderTarget();
};