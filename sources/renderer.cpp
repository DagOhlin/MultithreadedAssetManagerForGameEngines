#include "renderer.hpp"

#include <format>
#include "gltfLoader.hpp"
#include "resourceManager.hpp"

#include <cmath>
#include <numbers>

void Renderer::Initialize(const Window &window)
{
    CreateViewport(window);
    CreateDeviceAndSwapchain(window);
    CreateRenderTarget();
    CreateDepthBuffer(window);
    LoadShaders();
    CreateInputLayout();
    CreateRasterizerState();
    CreateSampler();

    CreateCamera();
    this->gameObjects.emplace_back();
    this->gameObjects.back().mesh = 6333907837073342634;
    this->gameObjects.back().texture = 11215322672202796301;
    // this->gameObjects.back().transform.scale = Vector3(2, 2, 2);
    //  this->gameObjects.back().transform.rotation.y = std::numbers::pi;
    this->gameObjects.back().transform.InitializeBuffer(this->device.Get());

    this->gameObjects.emplace_back();
    this->gameObjects.back().mesh = 1508608331571731836;
    this->gameObjects.back().texture = 16737321093888234713;
    this->gameObjects.back().transform.position.x = 10;
    // this->gameObjects.back().transform.rotation.y = std::numbers::pi / 2;
    // this->gameObjects.back().transform.scale = Vector3(2, 2, 2);
    this->gameObjects.back().transform.InitializeBuffer(this->device.Get());

    this->gameObjects.emplace_back();
    this->gameObjects.back().mesh = 13818003764664554658;
    this->gameObjects.back().texture = 16737321093888234713;
    this->gameObjects.back().transform.position.x = -10;
    // this->gameObjects.back().transform.scale = Vector3(2, 2, 2);
    //  this->gameObjects.back().transform.rotation.y = std::numbers::pi / 2;
    this->gameObjects.back().transform.InitializeBuffer(this->device.Get());
}

void Renderer::Shutdown()
{
    // ComPtrs delete themselves when going out of scope

    this->vertexShader.Shutdown();
    this->pixelShader.Shutdown();
}

void Renderer::Render()
{
    // Set rasterizer state
    this->immediateContext->RSSetState(this->rasterizer.GetRasterizerState());

    // Set sampler
    ID3D11SamplerState *s = this->sampler.GetSamplerState();
    immediateContext->PSSetSamplers(0, 1, &s);

    // Sets rendertarget and clears it
    const float clearColor[4] = {0, .5, .5, 1};
    ID3D11RenderTargetView *rtv = this->renderTargetView.Get();
    this->immediateContext->OMSetRenderTargets(1, &rtv, this->depthBuffer.GetDepthStencilView());
    this->immediateContext->ClearRenderTargetView(rtv, clearColor);

    // Clear depth stencil
    this->immediateContext->ClearDepthStencilView(this->depthBuffer.GetDepthStencilView(), D3D11_CLEAR_DEPTH | D3D11_CLEAR_STENCIL, 1, 0);
    this->immediateContext->OMSetDepthStencilState(this->depthBuffer.GetDepthStencilState(), 1);

    // Bind shaders
    this->vertexShader.BindShader(this->immediateContext.Get());
    this->pixelShader.BindShader(this->immediateContext.Get());

    // Set viewport
    this->immediateContext->RSSetViewports(1, &this->viewport);

    // Set input layout
    this->immediateContext->IASetInputLayout(this->inputLayout.GetInputLayout());
    this->immediateContext->IASetPrimitiveTopology(D3D11_PRIMITIVE_TOPOLOGY_TRIANGLELIST);

    // Bind camera
    auto cameraMatrix = this->camera.GetCameraMatrix();
    this->cameraBuffer.UpdateBuffer(this->immediateContext.Get(), &cameraMatrix);
    ID3D11Buffer *buffer = this->cameraBuffer.GetBuffer();
    this->immediateContext->VSSetConstantBuffers(0, 1, &buffer);

    for (auto &gameObject : this->gameObjects)
    {
        // Bind texture
        Texture *texture = resourceManager.LoadTexture(gameObject.texture);
        ID3D11ShaderResourceView *srv = texture->GetShaderResourceView();
        this->immediateContext->PSSetShaderResources(0, 1, &srv);

        // Bind mesh
        Mesh *mesh = resourceManager.LoadMesh(gameObject.mesh);
        auto &vb = mesh->GetVertexBuffer();
        UINT stride = vb.GetVertexSize();
        ID3D11Buffer *vBuff = vb.GetBuffer();
        UINT offset = 0;

        this->immediateContext->IASetVertexBuffers(0, 1, &vBuff, &stride, &offset);
        this->immediateContext->IASetIndexBuffer(mesh->GetIndexBuffer().GetBuffer(), DXGI_FORMAT_R32_UINT, 0);

        // Bind world matrix
        // gameObject.transform.rotation.y += 0.01;
        gameObject.transform.UpdateBuffer(this->immediateContext.Get());
        auto &wmBuffer = gameObject.transform.GetWorldMatrixBuffer();
        ID3D11Buffer *wmbuffer = wmBuffer.GetBuffer();
        this->immediateContext->VSSetConstantBuffers(1, 1, &wmbuffer);

        // Drawcall
        this->immediateContext->DrawIndexed(mesh->GetIndexBuffer().GetIndexCount(), 0, 0);
    }
}

void Renderer::Present()
{
    this->swapChain->Present(1, 0);
}

ID3D11Device *Renderer::GetDevice()
{
    return this->device.Get();
}

ID3D11DeviceContext *Renderer::getContext()
{
    return this->immediateContext.Get();
}

void Renderer::CreateViewport(const Window &window)
{
    uint32_t width, height;
    window.GetWindowSize(width, height);

    this->viewport.Width = static_cast<FLOAT>(width);
    this->viewport.Height = static_cast<FLOAT>(height);
    this->viewport.MinDepth = 0.0f;
    this->viewport.MaxDepth = 1.0f;
    this->viewport.TopLeftX = 0;
    this->viewport.TopLeftY = 0;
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
    deviceFlags |= D3D11_CREATE_DEVICE_DEBUG; // Uncomment to enable device debug

    HRESULT hr = D3D11CreateDeviceAndSwapChain(
        nullptr, D3D_DRIVER_TYPE_HARDWARE, nullptr, deviceFlags, nullptr, 0, D3D11_SDK_VERSION, &swapChainDesc,
        this->swapChain.GetAddressOf(), this->device.GetAddressOf(), nullptr, this->immediateContext.GetAddressOf());

    if (FAILED(hr))
    {
        throw std::runtime_error(std::format("Failed to create device and swapchain, HRESULT: 0x{:08X}", static_cast<unsigned long>(hr)).c_str());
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
        backBuffer->Release();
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
    rastDesc.CullMode = D3D11_CULL_NONE;
    rastDesc.DepthClipEnable = TRUE;
    rastDesc.FillMode = D3D11_FILL_SOLID;
    this->rasterizer.Initialize(this->device.Get(), &rastDesc);
}

void Renderer::LoadShaders()
{
    auto filepath = (std::filesystem::path(EXE_DIR));
    this->vertexShader.Initialize(this->device.Get(), ShaderType::VERTEX_SHADER, (filepath / "vs.cso").string());
    this->pixelShader.Initialize(this->device.Get(), ShaderType::PIXEL_SHADER, (filepath / "ps.cso").string());
}

void Renderer::CreateCamera()
{
    this->camera.transform.position.z = -5.0f;

    auto cameraMatrix = this->camera.GetCameraMatrix();
    this->cameraBuffer.Initialize(this->device.Get(), sizeof(Camera::CameraMatrixContainer), &cameraMatrix, D3D11_USAGE_DYNAMIC, D3D11_CPU_ACCESS_WRITE);
}
