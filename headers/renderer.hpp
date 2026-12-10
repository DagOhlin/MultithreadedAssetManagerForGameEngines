#pragma once

#include "common.hpp"
#include "window.hpp"
#include <wrl/client.h>
#include "depthBuffer.hpp"
#include "inputLayout.hpp"
#include "sampler.hpp"
#include "rasterizerState.hpp"
#include "shader.hpp"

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
    DepthBuffer depthBuffer;
    InputLayout inputLayout;
    Sampler sampler;
    RasterizerState rasterizer;
    Shader vertexShader;
    Shader pixelShader;

    void CreateDeviceAndSwapchain(const Window &window);
    void CreateRenderTarget();
    void CreateDepthBuffer(const Window &window);
    void CreateInputLayout();
    void CreateSampler();
    void CreateRasterizerState();
    void LoadShaders();
};