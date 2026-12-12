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

// Shortens very long input before it is repeated back in an error message,
// so a pasted paragraph does not fill the screen.
static std::string shortenForMessage(const std::string& text)
{
    const std::size_t longestShown = 20;

    if (text.length() <= longestShown)
    {
        return text;
    }

    return text.substr(0, longestShown) + "...";
}

int Input::readInt(const std::string& prompt, int minValue, int maxValue)
{
    while (true)
    {
        std::cout << prompt;
        std::string line = trim(readRawLine());

        // std::stoi fills this in with how many characters of the line it
        // turned into the number. It stays 0 when stoi finds no number at all.
        // It is declared outside the try block so the catch block can read it.
        std::size_t processedCharacters = 0;

        try
        {
            // std::stoi throws std::invalid_argument when the text does not
            // start with a number, and std::out_of_range when the number is
            // too large for an int.
            int value = std::stoi(line, &processedCharacters);

            // "2abc" converts to 2, but only 1 of its 4 characters was
            // processed. The whole line has to be the number, so reject it.
            if (processedCharacters != line.length())
            {
                throw std::invalid_argument("characters left over after the number");
            }

            if (value < minValue || value > maxValue)
            {
                throw std::out_of_range("number is outside the allowed range");
            }

            return value;
        }
        catch (const std::invalid_argument&)
        {
            if (line.empty())
            {
                std::cout << "  Nothing was typed.";
            }
            else if (processedCharacters > 0)
            {
                // The line started with a number, like "2abc" or "3.5".
                // Say how much of it counted so the problem is clear.
                std::cout << "  \"" << shortenForMessage(line) << "\" is not a whole number. Only the first "
                          << processedCharacters << " of its " << line.length()
                          << " characters could be read as a number.";
            }
            else
            {
                std::cout << "  \"" << shortenForMessage(line) << "\" is not a whole number.";
            }

            std::cout << " Please type a number from " << minValue << " to " << maxValue << ".\n";
        }
        catch (const std::out_of_range&)
        {
            std::cout << "  That number is not one of the choices. Please type a number from "
                      << minValue << " to " << maxValue << ".\n";
        }
    }
}

int Input::readChoice(const std::string& label, int minValue, int maxValue)
{
    std::string prompt = label + " (" + std::to_string(minValue) + "-" + std::to_string(maxValue) + "): ";
    return readInt(prompt, minValue, maxValue);
}

std::string Input::readLine(const std::string& prompt, std::size_t maxLength)
{
    while (true)
    {
        std::cout << prompt;
        std::string line = trim(readRawLine());

        if (line.empty())
        {
            std::cout << "  Please type at least one character.\n";
        }
        else if (line.length() > maxLength)
        {
            std::cout << "  That is " << line.length() << " characters long. Please use "
                      << maxLength << " or fewer.\n";
        }
        else
        {
            return line;
        }
    }
}

void Input::waitForEnter()
{
    std::cout << "\nPress Enter to continue...";
    readRawLine();
}
