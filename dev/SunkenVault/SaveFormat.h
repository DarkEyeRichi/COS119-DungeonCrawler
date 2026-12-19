#pragma once

#include "Item.h"

#include <istream>
#include <ostream>
#include <string>
#include <vector>

// Helpers for the save file. Every line in the file is "label=value", for
// example "health=24". Each class writes and reads its own lines with these
// functions, so the format is decided in one place.
//
// Every read function returns false when the next line is not what was
// expected. The caller stops loading as soon as one of them fails, so a
// damaged file can never be half read and then played.
namespace SaveFormat
{
    void writeText(std::ostream& out, const std::string& label, const std::string& text);
    void writeNumber(std::ostream& out, const std::string& label, int number);

    // Writes a yes or no as 1 or 0.
    void writeFlag(std::ostream& out, const std::string& label, bool flag);

    // Writes how many items there are and then one line for each item.
    void writeItems(std::ostream& out, const std::string& label, const std::vector<Item>& items);

    // Reads the next line, checks that it starts with this label, and gives
    // back the text after the equals sign.
    bool readText(std::istream& in, const std::string& label, std::string& text);

    // Reads a line the same way and converts it to a whole number. The
    // number has to be from minValue to maxValue.
    bool readNumber(std::istream& in, const std::string& label, int minValue, int maxValue, int& number);

    // Reads a yes or no that was written as 1 or 0.
    bool readFlag(std::istream& in, const std::string& label, bool& flag);

    // Reads a list that writeItems wrote. The list passed in is emptied first.
    bool readItems(std::istream& in, const std::string& label, std::vector<Item>& items);
}
