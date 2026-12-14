#include "game.hpp"

#include "defaultAllocator.hpp"
#include "poolAllocator.hpp"
#include "stackAllocator.hpp"
#include "timer.hpp"

#include "window.hpp"
#include "renderer.hpp"
#include "resourceManager.hpp"
#include "imGuiManager.hpp"

void Game::Run()
{
    // auto filepath = (std::filesystem::path(PACKAGE_DIR) / "test.zip").string();

    
    
    
    
    
    Window window;
    window.Initialize();

    Renderer renderer;
    renderer.Initialize(window);
    resourseManager.Initialize(renderer.getDevice());
    this->imguiManager.InitalizeImgui(window.GetHWND(), renderer.GetDevice(), renderer.GetContext());
    // main loop
    bool running = true;
    while (running)
    {
        this->imguiManager.imguiAtFrameStart();
        running = window.HandleEvents();

        renderer.Render();
        this->imguiManager.imguiAtFrameEnd();
        renderer.Present();
    }

    // cleanup
    renderer.Shutdown();
    window.Shutdown();
    resourseManager.ShutDown();
}
