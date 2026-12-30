#include "window.hpp"

void Window::Initialize(const std::string name, const uint32_t width, const uint32_t height)
{
    // Creates window, scaling it using monitor scale
    // Monitor scale doesn't work on my monitor tho so maybe remove that?

    float main_scale = SDL_GetDisplayContentScale(SDL_GetPrimaryDisplay());
    if (main_scale <= 0.0f)
        main_scale = 1.0f; // fallback if the query fails

    this->sdlWindow = SDL_CreateWindow(name.c_str(), (int)(width * main_scale), (int)(height * main_scale), SDL_WINDOW_HIGH_PIXEL_DENSITY);

    // Check window size
    int w, h;
    SDL_GetWindowSize(this->sdlWindow, &w, &h);
    printf("Window size: %d x %d\n", w, h);

    if (this->sdlWindow == nullptr)
    {
        printf("Error: SDL_CreateWindow(): %s\n", SDL_GetError());
        throw std::runtime_error("Window Error");
    }

    // Center the window
    SDL_SetWindowPosition(this->sdlWindow, SDL_WINDOWPOS_CENTERED, SDL_WINDOWPOS_CENTERED);

    // Set hwnd for d3d11 stuff
    this->hWnd = (HWND)SDL_GetPointerProperty(SDL_GetWindowProperties(this->sdlWindow), SDL_PROP_WINDOW_WIN32_HWND_POINTER, nullptr);
}

void Window::Shutdown()
{
    SDL_DestroyWindow(this->sdlWindow);
    this->sdlWindow = nullptr;

    SDL_Quit();
}

bool Window::HandleEvents()
{
    // just handles simple events for now
    // if we need actual input this would make calls to an input class instead

    SDL_Event event;
    while (SDL_PollEvent(&event))
    {
        if (event.type == SDL_EVENT_QUIT)
            return false;
        if (event.type == SDL_EVENT_WINDOW_CLOSE_REQUESTED && event.window.windowID == SDL_GetWindowID(this->sdlWindow))
            return false;

        //Only needed for handing over input event to imgui
        ImGui_ImplSDL3_ProcessEvent(&event);
    }
    if (SDL_GetWindowFlags(this->sdlWindow) & SDL_WINDOW_MINIMIZED)
    {
        // waits a bit to not waste resources
        SDL_Delay(10);
    }

    return true;
}

HWND Window::GetHWND() const
{
    return this->hWnd;
}

SDL_Window *Window::getSDLWindow()
{
    return this->sdlWindow;
}

void Window::GetWindowSize(uint32_t &width, uint32_t &height) const
{
    if (this->sdlWindow == nullptr)
        throw std::runtime_error("SDL is not initialized?");

    int w, h;
    SDL_GetWindowSize(this->sdlWindow, &w, &h);
    width = w;
    height = h;
}
