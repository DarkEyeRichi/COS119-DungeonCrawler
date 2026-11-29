#include "Input.h"

#include <iostream>
#include <stdexcept>

int main()
{
    try
    {
        bool running = true;

        while (running)
        {
            std::cout << "\n=== SUNKEN VAULT ===\n";
            std::cout << "1. New Game\n";
            std::cout << "2. Quit\n";

            int choice = Input::readInt("Choose an option (1-2): ", 1, 2);

            if (choice == 1)
            {
                std::cout << "\nThe dungeon is still being built. Check back soon!\n";
            }
            else
            {
                running = false;
            }
        }

        std::cout << "\nThanks for playing!\n";
    }
    catch (const std::runtime_error& error)
    {
        // Thrown by the Input helpers when no more input can be read.
        std::cout << "\n" << error.what() << "\n";
    }

    return 0;
}
