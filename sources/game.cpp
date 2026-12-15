#include "game.hpp"

#include "defaultAllocator.hpp"
#include "poolAllocator.hpp"
#include "stackAllocator.hpp"
#include "timer.hpp"

#include "window.hpp"
#include "renderer.hpp"
#include "resourceManager.hpp"

void Game::Run()
{
    // auto filepath = (std::filesystem::path(PACKAGE_DIR) / "test.zip").string();

    Window window;
    window.Initialize();

    Renderer renderer;
    renderer.Initialize(window);

    this->imguiManager.InitalizeImgui(window.GetHWND(), renderer.getDevice(), renderer.getContext(), window);
    resourceManager.Initialize(renderer.getDevice());

    // main loop
    bool running = true;
    while (running)
    {
        this->imguiManager.imguiAtFrameStart();
        running = window.HandleEvents();

        renderer.Render();
        this->imguiManager.imguiAtFrameEnd();
        renderer.Present();

        resourceManager.AgeResources();
    }

    // cleanup
    renderer.Shutdown();
    window.Shutdown();
    resourceManager.ShutDown();
}
