#pragma once

#include "Enemy.h"
#include "Item.h"

#include <string>
#include <vector>

// One cell of the dungeon grid. A cell is either a room the player can
// walk into or solid rock that blocks the way.
class Room
{
public:
    // Creates a cell of solid rock.
    Room();

    // Creates a room the player can enter.
    Room(const std::string& name, const std::string& description);

    const std::string& getName() const;
    const std::string& getDescription() const;
    bool isWall() const;
    bool isVisited() const;
    void markVisited();

    // The room does not own its enemy. The Dungeon creates and deletes every
    // Enemy; the room only keeps a pointer to the one standing in it.
    // The pointer is nullptr when the room has no enemy.
    void setEnemy(Enemy* enemy);
    Enemy* getEnemy() const;
    bool hasLivingEnemy() const;

    void addItem(const Item& item);
    bool hasItems() const;
    const std::vector<Item>& getItems() const;

    // Hands every item on the floor to the caller and leaves the room empty.
    std::vector<Item> takeItems();

private:
    std::string m_name;
    std::string m_description;
    bool m_isWall;
    bool m_visited;
    Enemy* m_enemy;
    std::vector<Item> m_items;
};
