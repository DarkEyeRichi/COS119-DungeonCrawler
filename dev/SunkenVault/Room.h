#pragma once

#include "Enemy.h"
#include "Item.h"

#include <istream>
#include <ostream>
#include <string>
#include <vector>

// Something extra the player can do in a room on top of the usual menu.
// Most rooms have nothing.
enum class RoomFeature
{
    None,
    Shrine,
    Trader
};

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

    // A revealed room shows on the map and in the Move menu even though the
    // player has not walked into it. isKnown is true for visited or revealed.
    void reveal();
    bool isKnown() const;

    // The special thing this room offers, and whether it has been used up.
    void setFeature(RoomFeature feature);
    RoomFeature getFeature() const;
    bool isFeatureUsed() const;
    void markFeatureUsed();

    // The room does not own its enemy. The Dungeon owns every Enemy through
    // a unique_ptr. The room only keeps a plain pointer to the one standing in it.
    // The pointer is nullptr when the room has no enemy.
    void setEnemy(Enemy* enemy);
    Enemy* getEnemy() const;
    bool hasLivingEnemy() const;

    void addItem(const Item& item);
    bool hasItems() const;
    const std::vector<Item>& getItems() const;

    // Hands every item on the floor to the caller and leaves the room empty.
    std::vector<Item> takeItems();

    // Hidden items are not listed with the room and cannot be picked up
    // until the player searches the room with Look around.
    void addHiddenItem(const Item& item);
    bool hasHiddenItems() const;

    // Moves every hidden item onto the floor and returns what was found.
    std::vector<Item> revealHiddenItems();

    // A trap goes off when the player grabs the items in the room without
    // looking first. Searching the room finds it and makes it safe.
    void setTrap(const std::string& description, int damage);
    bool hasArmedTrap() const;
    const std::string& getTrapDescription() const;
    int getTrapDamage() const;
    void disarmTrap();

    // Writes what can change in a room during a run: whether it has been
    // visited, revealed and used, whether its trap is still armed, and the
    // items on the floor and hidden in it. The enemy is saved by the Dungeon.
    void save(std::ostream& out) const;

    // Reads back what save wrote. Returns false when the file is damaged
    // or the lines belong to a different room.
    bool load(std::istream& in);

private:
    std::string m_name;
    std::string m_description;
    bool m_isWall;
    bool m_visited;
    Enemy* m_enemy;
    std::vector<Item> m_items;
    std::vector<Item> m_hiddenItems;
    std::string m_trapDescription;
    int m_trapDamage;
    bool m_trapArmed;
    bool m_revealed;
    RoomFeature m_feature;
    bool m_featureUsed;
};
