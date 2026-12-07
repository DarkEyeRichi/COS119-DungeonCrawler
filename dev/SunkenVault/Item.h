#pragma once

#include <string>

// The kinds of things the player can find in the dungeon.
enum class ItemType
{
    Potion,
    Weapon,
    Treasure,
    Note
};

// One object the player can pick up and carry.
class Item
{
public:
    Item(const std::string& name, ItemType type, int value);

    const std::string& getName() const;
    ItemType getType() const;
    int getValue() const;

    // Short text for menus, for example "Rusty Sword (weapon, +3 attack)".
    std::string getDescription() const;

private:
    std::string m_name;
    ItemType m_type;

    // What the number means depends on the type:
    // Potion = health restored, Weapon = attack bonus, Treasure = gold value,
    // Note = which journal page it is.
    int m_value;
};
