#pragma once

#include <string>

// Reusable input helpers used by every menu and prompt in the game.
//
// Each function reads a whole line of text and then converts it inside a
// try/catch block. Because the whole line is always consumed, letters,
// symbols, blank lines and out-of-range numbers can never leave the input
// stream in a broken state or trap the program in an infinite loop.
namespace Input
{
    // Keeps asking until the user types a whole number from minValue to maxValue.
    int readInt(const std::string& prompt, int minValue, int maxValue);

    // Keeps asking until the user types at least one visible character.
    std::string readLine(const std::string& prompt);

    // Pauses so the user can read the screen before the next menu appears.
    void waitForEnter();
}
