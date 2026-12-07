#include "game.hpp"

#include "defaultAllocator.hpp"
#include "poolAllocator.hpp"
#include "stackAllocator.hpp"
#include "timer.hpp"

#include "window.hpp"
#include "renderer.hpp"
#include "audioManager.hpp"

void Game::Run()
{
    // auto filepath = (std::filesystem::path(PACKAGE_DIR) / "test.zip").string();

    Window window;
    window.Initialize();

    Renderer renderer;
    renderer.Initialize(window);

    AudioManager audioManager;
    audioManager.Initialize();
    auto musicPath = (std::filesystem::path(PACKAGE_DIR) / "LethalContact.wav").string();
    MusicTrack* music = audioManager.LoadMusicTrack(musicPath);
    music->Play();

    // main loop
    bool running = true;
    while (running)
    {
        running = window.HandleEvents();

        renderer.Render();
        renderer.Present();

        audioManager.Update();
    }

    // cleanup
    renderer.Shutdown();
    window.Shutdown();
}
