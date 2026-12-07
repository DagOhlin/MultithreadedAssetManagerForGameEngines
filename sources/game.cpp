#include "game.hpp"

#include "defaultAllocator.hpp"
#include "poolAllocator.hpp"
#include "stackAllocator.hpp"
#include "timer.hpp"
#include "resourceManager.hpp"

void Game::Run()
{
    // auto filepath = (std::filesystem::path(PACKAGE_DIR) / "test.zip").string();
    std::cout << "This is game!" << std::endl;
    ResourceManager resourseManager;
    resourseManager.Initialize();
}
