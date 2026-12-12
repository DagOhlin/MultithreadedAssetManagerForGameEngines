#include <iostream>
#include "game.hpp"

int main(int argc, char *argv[])
{
    std::cout << "Starting..." << std::endl;

    try
    {
        Game game;
        game.Run();
    }
    catch (const std::runtime_error &e)
    {
        std::cout << e.what() << std::endl;
    }

    std::cout << "Shutting down..." << std::endl;
}