#pragma once

#include "common.hpp"
#include "window.hpp"
#include <wrl/client.h>
#include "depthBuffer.hpp"
#include "inputLayout.hpp"
#include "sampler.hpp"
#include "rasterizerState.hpp"
#include "shader.hpp"
#include "mesh.hpp"
#include "camera.hpp"
#include "constantBuffer.hpp"
#include "transform.hpp"
#include "textureLoader.hpp"
#include "gameObject.hpp"
#include "chunkCulling.hpp"

class Renderer
{
public:
    Renderer() = default;
    ~Renderer() = default;

    void Initialize(const Window &window);
    void Shutdown();

    void Render();
    void Present();

    ID3D11Device *GetDevice();
    ID3D11DeviceContext *getContext();

private:
    Microsoft::WRL::ComPtr<ID3D11Device> device;
    Microsoft::WRL::ComPtr<ID3D11DeviceContext> immediateContext;
    Microsoft::WRL::ComPtr<IDXGISwapChain> swapChain;
    Microsoft::WRL::ComPtr<ID3D11RenderTargetView> renderTargetView;
    D3D11_VIEWPORT viewport;

    DepthBuffer depthBuffer;
    InputLayout inputLayout;
    Sampler sampler;
    RasterizerState rasterizer;
    Shader vertexShader;
    Shader pixelShader;

    Camera camera;
    ConstantBuffer cameraBuffer;
    Camera topDownCamera;
    bool topDown = false; // Changes which camera is used

    ChunkCulling culling;

    void CreateViewport(const Window &window);
    void CreateDeviceAndSwapchain(const Window &window);
    void CreateRenderTarget();
    void CreateDepthBuffer(const Window &window);
    void CreateInputLayout();
    void CreateSampler();
    void CreateRasterizerState();
    void LoadShaders();

    void CreateCamera();
};