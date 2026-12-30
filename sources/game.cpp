#include "game.hpp"

#include "defaultAllocator.hpp"
#include "poolAllocator.hpp"
#include "stackAllocator.hpp"
#include "timer.hpp"

#include "window.hpp"
#include "renderer.hpp"
#include "resourceManager.hpp"
#include "audioManager.hpp"
#include "tests.hpp"

// jsut for printing fps
static void ShowFpsWindow()
{
    float fps = ImGui::GetIO().Framerate;

    ImGui::SetNextWindowPos(ImVec2(10, 10), ImGuiCond_FirstUseEver);
    ImGui::Begin("FPS", nullptr, ImGuiWindowFlags_AlwaysAutoResize);
    ImGui::Text("%.0f fps (%.2f ms)", fps, fps > 0.0f ? 1000.0f / fps : 0.0f);
    ImGui::End();
}

void Game::Run()
{
    // auto filepath = (std::filesystem::path(PACKAGE_DIR) / "test.zip").string();

    Window window;
    window.Initialize();

    Renderer renderer;
    renderer.Initialize(window);

    this->imguiManager.InitalizeImgui(window.GetHWND(), renderer.GetDevice(), renderer.getContext(), window);
    resourceManager.Initialize(renderer.GetDevice(), false, 10);
    // resourceManager.Initialize(renderer.GetDevice(), false, 20);
    resourceManager.runPackager();
    AudioManager audioManager;
    audioManager.Initialize();

    Tests tests;
    tests.Initialize(renderer.GetDevice());

    MusicTrack *music1 = resourceManager.LoadMusicTrack(12711895794211034651);
    // MusicTrack* music2 = resourceManager.LoadMusicTrack(musicPath2);
    // MusicTrack* music3 = resourceManager.LoadMusicTrack(musicPath3);

    music1->Play();
    // music2->Play();
    // music3->Play();

    // main loop
    bool running = true;
    while (running)
    {
        this->imguiManager.imguiAtFrameStart();
        resourceManager.PushSample();

        running = window.HandleEvents();
        ShowFpsWindow();
        tests.UpdateTests();

        music1->UpdateBufferStream();
        renderer.Render();
        resourceManager.BuildImGuiWidgets();
        resourceManager.DrawHistogram();
        this->imguiManager.imguiAtFrameEnd();
        renderer.Present();

        resourceManager.AgeResources();
    }

    // cleanup
    audioManager.ShutDown();
    renderer.Shutdown();
    window.Shutdown();
    resourceManager.ShutDown();
}
