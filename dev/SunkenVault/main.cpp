#include "Game.h"

#include <iostream>
#include <stdexcept>

int main()
{
    try
    {
        Game game;
        game.run();
    }
    catch (const std::runtime_error& error)
    {
        // Thrown by the Input helpers when no more input can be read,
        // so the program ends cleanly instead of looping forever.
        std::cout << "\n" << error.what() << "\n";
    }

    return 0;
}
