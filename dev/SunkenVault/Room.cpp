#include "Room.h"

Room::Room()
    : m_name("Solid Rock"), m_description(""), m_isWall(true), m_visited(false), m_enemy(nullptr)
{
}

Room::Room(const std::string& name, const std::string& description)
    : m_name(name), m_description(description), m_isWall(false), m_visited(false), m_enemy(nullptr)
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
