#include "Input.h"

#include <iostream>
#include <stdexcept>

// Reads one full line from the keyboard.
// If the input stream has closed (for example the console window was closed),
// there will never be more input, so we throw instead of looping forever.
// main() catches this and ends the program cleanly.
static std::string readRawLine()
{
    std::string line;

    if (!std::getline(std::cin, line))
    {
        throw std::runtime_error("Input was closed. Exiting Sunken Vault.");
    }

    return line;
}

// Removes spaces and tabs from the start and end of the text,
// so an answer like " 2 " is still treated as 2.
static std::string trim(const std::string& text)
{
    const std::string whitespace = " \t\r\n";

    std::size_t first = text.find_first_not_of(whitespace);
    if (first == std::string::npos)
    {
        return "";
    }

    std::size_t last = text.find_last_not_of(whitespace);
    return text.substr(first, last - first + 1);
}

int Input::readInt(const std::string& prompt, int minValue, int maxValue)
{
    while (true)
    {
        std::cout << prompt;
        std::string line = trim(readRawLine());

        try
        {
            // std::stoi throws std::invalid_argument when the text is not a number
            // and std::out_of_range when the number is too large for an int.
            std::size_t charactersUsed = 0;
            int value = std::stoi(line, &charactersUsed);

            // "12abc" converts to 12 but leaves "abc" unused, so reject it.
            if (charactersUsed != line.size())
            {
                throw std::invalid_argument("extra characters after the number");
            }

            if (value < minValue || value > maxValue)
            {
                throw std::out_of_range("number is outside the allowed range");
            }

            return value;
        }
        catch (const std::invalid_argument&)
        {
            std::cout << "  That is not a whole number. Please type a number from "
                      << minValue << " to " << maxValue << ".\n";
        }
        catch (const std::out_of_range&)
        {
            std::cout << "  That number is not one of the choices. Please type a number from "
                      << minValue << " to " << maxValue << ".\n";
        }
    }
}

std::string Input::readLine(const std::string& prompt)
{
    while (true)
    {
        std::cout << prompt;
        std::string line = trim(readRawLine());

        if (!line.empty())
        {
            return line;
        }

        std::cout << "  Please type at least one character.\n";
    }
}

void Input::waitForEnter()
{
    std::cout << "\nPress Enter to continue...";
    readRawLine();
}
