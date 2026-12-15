#include "game.hpp"

#include "defaultAllocator.hpp"
#include "poolAllocator.hpp"
#include "stackAllocator.hpp"
#include "timer.hpp"

#include "window.hpp"
#include "renderer.hpp"
#include "resourceManager.hpp"
#include "audioManager.hpp"

void Game::Run()
{
    // auto filepath = (std::filesystem::path(PACKAGE_DIR) / "test.zip").string();

    Window window;
    window.Initialize();

    Renderer renderer;
    renderer.Initialize(window);
    
    this->imguiManager.InitalizeImgui(window.GetHWND(), renderer.getDevice(), renderer.getContext(), window);
    resourceManager.Initialize(renderer.getDevice());

    AudioManager audioManager;
    audioManager.Initialize();
    
    auto musicPath1 = (std::filesystem::path(PACKAGE_DIR) / "LethalContact.wav").string();
    auto musicPath2 = (std::filesystem::path(PACKAGE_DIR) / "Sneak16.wav").string();
    auto musicPath3 = (std::filesystem::path(PACKAGE_DIR) / "WaitingForActionDemo.wav").string();
    MusicTrack* music1 = audioManager.LoadMusicTrack(musicPath1);
    MusicTrack* music2 = audioManager.LoadMusicTrack(musicPath2);
    MusicTrack* music3 = audioManager.LoadMusicTrack(musicPath3);

    music1->Play();
    music2->Play();
    music3->Play();

    // main loop
    bool running = true;
    while (running)
    {
        this->imguiManager.imguiAtFrameStart();
        running = window.HandleEvents();

        renderer.Render();
        this->imguiManager.imguiAtFrameEnd();
        renderer.Present();

        audioManager.Update();
    }

    // cleanup
    audioManager.ShutDown();
    renderer.Shutdown();
    window.Shutdown();
    resourceManager.ShutDown();
}
