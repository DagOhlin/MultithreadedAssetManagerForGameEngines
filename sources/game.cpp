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
    resourseManager.Initialize(renderer.getDevice());
    resourseManager.LoadMesh(1);
    // main loop
    bool running = true;
    while (running)
    {
        running = window.HandleEvents();

        renderer.Render();
        renderer.Present();
    }

    // cleanup
    renderer.Shutdown();
    window.Shutdown();
    resourseManager.ShutDown();
}
