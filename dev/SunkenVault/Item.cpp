#include "Item.h"

Item::Item(const std::string& name, ItemType type, int value)
    : m_name(name), m_type(type), m_value(value)
{
}

const std::string& Item::getName() const
{
    return m_name;
}

ItemType Item::getType() const
{
    return m_type;
}

int Item::getValue() const
{
    return m_value;
}

std::string Item::getDescription() const
{
    if (m_type == ItemType::Potion)
    {
        return m_name + " (potion, restores " + std::to_string(m_value) + " health)";
    }

    if (m_type == ItemType::Weapon)
    {
        return m_name + " (weapon, +" + std::to_string(m_value) + " attack)";
    }

    if (m_type == ItemType::Note)
    {
        return m_name + " (something to read)";
    }

    return m_name + " (treasure, worth " + std::to_string(m_value) + " gold)";
}
