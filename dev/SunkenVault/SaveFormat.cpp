#include "SaveFormat.h"

#include <sstream>
#include <stdexcept>

// Comes between the label and the value on every line.
const char LABEL_END = '=';

// The label in front of every item, and what comes between the three parts
// of an item line: type|value|name
const std::string ITEM_LABEL = "item";
const char ITEM_SEPARATOR = '|';

// Limits for a list of items in the file. A real run never gets close to
// them. They stop a damaged number from being loaded as if it were real.
const int MAX_ITEMS_IN_LIST = 100;
const int MAX_ITEM_VALUE = 10000;

// Converts text to a whole number. The whole text has to be the number,
// the same rule the menus use for what the player types.
static bool toNumber(const std::string& text, int& number)
{
    try
    {
        std::size_t processedCharacters = 0;
        number = std::stoi(text, &processedCharacters);
        return processedCharacters == text.length();
    }
    catch (const std::invalid_argument&)
    {
        return false;
    }
    catch (const std::out_of_range&)
    {
        return false;
    }
}

void SaveFormat::writeText(std::ostream& out, const std::string& label, const std::string& text)
{
    out << label << LABEL_END << text << "\n";
}

void SaveFormat::writeNumber(std::ostream& out, const std::string& label, int number)
{
    out << label << LABEL_END << number << "\n";
}

void SaveFormat::writeFlag(std::ostream& out, const std::string& label, bool flag)
{
    writeNumber(out, label, flag ? 1 : 0);
}

void SaveFormat::writeItems(std::ostream& out, const std::string& label, const std::vector<Item>& items)
{
    writeNumber(out, label, static_cast<int>(items.size()));

    for (const Item& item : items)
    {
        // The type is written as its number in the ItemType enum. The name
        // is last so it can be read back as "the rest of the line".
        out << ITEM_LABEL << LABEL_END << static_cast<int>(item.getType()) << ITEM_SEPARATOR
            << item.getValue() << ITEM_SEPARATOR << item.getName() << "\n";
    }
}

bool SaveFormat::readText(std::istream& in, const std::string& label, std::string& text)
{
    std::string line;

    // getline fails when the file ended before this line.
    if (!std::getline(in, line))
    {
        return false;
    }

    // The line has to start with the label and the equals sign.
    std::string start = label + LABEL_END;

    if (line.substr(0, start.length()) != start)
    {
        return false;
    }

    text = line.substr(start.length());
    return true;
}

bool SaveFormat::readNumber(std::istream& in, const std::string& label, int minValue, int maxValue, int& number)
{
    std::string text;

    if (!readText(in, label, text) || !toNumber(text, number))
    {
        return false;
    }

    return number >= minValue && number <= maxValue;
}

bool SaveFormat::readFlag(std::istream& in, const std::string& label, bool& flag)
{
    int number = 0;

    if (!readNumber(in, label, 0, 1, number))
    {
        return false;
    }

    flag = (number == 1);
    return true;
}

// Reads one item line, turns it back into an Item and adds it to the list.
static bool readItem(std::istream& in, std::vector<Item>& items)
{
    std::string text;

    if (!SaveFormat::readText(in, ITEM_LABEL, text))
    {
        return false;
    }

    // A stringstream lets getline split the text at each separator.
    std::istringstream parts(text);
    std::string typeText;
    std::string valueText;
    std::string name;

    std::getline(parts, typeText, ITEM_SEPARATOR);
    std::getline(parts, valueText, ITEM_SEPARATOR);
    std::getline(parts, name);

    int typeNumber = 0;
    int value = 0;

    if (name.empty() || !toNumber(typeText, typeNumber) || !toNumber(valueText, value))
    {
        return false;
    }

    // Note is the last type in the enum, so its number is the highest one
    // that is a real type.
    if (typeNumber < 0 || typeNumber > static_cast<int>(ItemType::Note))
    {
        return false;
    }

    if (value < 0 || value > MAX_ITEM_VALUE)
    {
        return false;
    }

    items.push_back(Item(name, static_cast<ItemType>(typeNumber), value));
    return true;
}

bool SaveFormat::readItems(std::istream& in, const std::string& label, std::vector<Item>& items)
{
    int count = 0;

    if (!readNumber(in, label, 0, MAX_ITEMS_IN_LIST, count))
    {
        return false;
    }

    items.clear();

    for (int i = 0; i < count; ++i)
    {
        if (!readItem(in, items))
        {
            return false;
        }
    }

    return true;
}
