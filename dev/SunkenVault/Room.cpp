#include "Room.h"

#include "SaveFormat.h"

Room::Room()
    : m_name("Solid Rock"), m_description(""), m_isWall(true), m_visited(false), m_enemy(nullptr),
      m_trapDamage(0), m_trapArmed(false), m_revealed(false),
      m_feature(RoomFeature::None), m_featureUsed(false)
{
}

Room::Room(const std::string& name, const std::string& description)
    : m_name(name), m_description(description), m_isWall(false), m_visited(false), m_enemy(nullptr),
      m_trapDamage(0), m_trapArmed(false), m_revealed(false),
      m_feature(RoomFeature::None), m_featureUsed(false)
{
}

const std::string& Room::getName() const
{
    return m_name;
}

const std::string& Room::getDescription() const
{
    return m_description;
}

bool Room::isWall() const
{
    return m_isWall;
}

bool Room::isVisited() const
{
    return m_visited;
}

void Room::markVisited()
{
    m_visited = true;
}

void Room::reveal()
{
    m_revealed = true;
}

bool Room::isKnown() const
{
    return m_visited || m_revealed;
}

void Room::setFeature(RoomFeature feature)
{
    m_feature = feature;
}

RoomFeature Room::getFeature() const
{
    return m_feature;
}

bool Room::isFeatureUsed() const
{
    return m_featureUsed;
}

void Room::markFeatureUsed()
{
    m_featureUsed = true;
}

void Room::setEnemy(Enemy* enemy)
{
    m_enemy = enemy;
}

Enemy* Room::getEnemy() const
{
    return m_enemy;
}

bool Room::hasLivingEnemy() const
{
    // Check for nullptr first so we never use a pointer that points to nothing.
    return m_enemy != nullptr && m_enemy->isAlive();
}

void Room::addItem(const Item& item)
{
    m_items.push_back(item);
}

bool Room::hasItems() const
{
    return !m_items.empty();
}

const std::vector<Item>& Room::getItems() const
{
    return m_items;
}

std::vector<Item> Room::takeItems()
{
    std::vector<Item> taken = m_items;
    m_items.clear();
    return taken;
}

void Room::addHiddenItem(const Item& item)
{
    m_hiddenItems.push_back(item);
}

bool Room::hasHiddenItems() const
{
    return !m_hiddenItems.empty();
}

std::vector<Item> Room::revealHiddenItems()
{
    std::vector<Item> found = m_hiddenItems;

    // Once found, the items lie on the floor like anything else in the room.
    for (const Item& item : found)
    {
        m_items.push_back(item);
    }

    m_hiddenItems.clear();
    return found;
}

void Room::setTrap(const std::string& description, int damage)
{
    m_trapDescription = description;
    m_trapDamage = damage;
    m_trapArmed = true;
}

bool Room::hasArmedTrap() const
{
    return m_trapArmed;
}

const std::string& Room::getTrapDescription() const
{
    return m_trapDescription;
}

int Room::getTrapDamage() const
{
    return m_trapDamage;
}

void Room::disarmTrap()
{
    m_trapArmed = false;
}

void Room::save(std::ostream& out) const
{
    // The name is written so load can check it is reading the right room.
    SaveFormat::writeText(out, "room", m_name);
    SaveFormat::writeFlag(out, "visited", m_visited);
    SaveFormat::writeFlag(out, "revealed", m_revealed);
    SaveFormat::writeFlag(out, "featureUsed", m_featureUsed);
    SaveFormat::writeFlag(out, "trapArmed", m_trapArmed);
    SaveFormat::writeItems(out, "floor", m_items);
    SaveFormat::writeItems(out, "hidden", m_hiddenItems);
}

bool Room::load(std::istream& in)
{
    std::string savedName;
    bool featureUsed = false;
    bool trapArmed = false;

    if (!SaveFormat::readText(in, "room", savedName) || savedName != m_name)
    {
        return false;
    }

    if (!SaveFormat::readFlag(in, "visited", m_visited)
        || !SaveFormat::readFlag(in, "revealed", m_revealed)
        || !SaveFormat::readFlag(in, "featureUsed", featureUsed)
        || !SaveFormat::readFlag(in, "trapArmed", trapArmed))
    {
        return false;
    }

    // A room with nothing special in it cannot have used it up, and a room
    // that was built without a trap cannot have one that is armed.
    if (featureUsed && m_feature == RoomFeature::None)
    {
        return false;
    }

    if (trapArmed && !m_trapArmed)
    {
        return false;
    }

    m_featureUsed = featureUsed;
    m_trapArmed = trapArmed;

    // readItems empties each list first, so the saved items replace the
    // ones the room was built with.
    return SaveFormat::readItems(in, "floor", m_items)
        && SaveFormat::readItems(in, "hidden", m_hiddenItems);
}
