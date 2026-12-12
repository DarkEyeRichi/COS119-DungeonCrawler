#pragma once

#include <cstddef>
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
    // The whole line has to be the number. Input that only starts with a
    // number, like "2abc" or "3.5", is rejected.
    int readInt(const std::string& prompt, int minValue, int maxValue);

    // Asks for one of the numbered choices in a menu. The range is added to
    // the label, so readChoice("Choose a direction", 1, 5) asks
    // "Choose a direction (1-5): ". Because the prompt is built from the same
    // two numbers that are checked, the text and the check cannot disagree.
    int readChoice(const std::string& label, int minValue, int maxValue);

    // Keeps asking until the user types at least one visible character and
    // no more than maxLength characters.
    std::string readLine(const std::string& prompt, std::size_t maxLength);

    // Pauses so the user can read the screen before the next menu appears.
    void waitForEnter();
}
