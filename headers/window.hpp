#pragma once

#include <string>
#include <d3d11.h>
#include <SDL3/SDL.h>

//This is only needed for handing over the input event to imgui so its window
//isn't burned into the actual game window permanently
#include "imgui_impl_sdl3.h"

#include "common.hpp"
#include <memory>

class Window
{
public:
    Window() = default;
    ~Window() = default;

    void Initialize(const std::string name = "MultithreadedAssetManagerForGameEngines", const uint32_t width = 1024u, const uint32_t height = 576u);
    void Shutdown();

    bool HandleEvents();

    HWND GetHWND() const;

    SDL_Window* getSDLWindow();

    void GetWindowSize(uint32_t &width, uint32_t &height) const;

private:
    SDL_Window *sdlWindow; // Sdl's window
    HWND hWnd;             // Windows' window
};
