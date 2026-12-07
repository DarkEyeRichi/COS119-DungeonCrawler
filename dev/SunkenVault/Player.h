#pragma once

#include "Item.h"
#include "Journal.h"

#include <string>
#include <vector>

// Who the character was before entering the vault. The player picks one
// at the start of a run and it changes the starting stats.
enum class Background
{
    Diver,
    Guard,
    Smuggler
};

// The character the user controls: health, attack, position and inventory.
class Player
{
public:
    Player(const std::string& name, Background background);

    const std::string& getName() const;
    Background getBackground() const;

    // The background as a word for menus, for example "Diver".
    std::string getBackgroundName() const;
    int getHealth() const;
    int getMaxHealth() const;
    int getRow() const;
    int getCol() const;
    bool isAlive() const;

    // Base attack plus the bonus from the best weapon being carried.
    int getAttackPower() const;

    // Raises the base attack for the rest of the run.
    void addAttackBonus(int amount);

    void setPosition(int row, int col);

    // Counts one step into a new room. The run summary shows the total and
    // the speed bonus is worked out from it.
    void countMove();
    int getMoveCount() const;

    // Lowers health by the amount given. Health never drops below zero.
    void takeDamage(int amount);

    // Restores health without going above the maximum.
    // Returns how much health was actually restored.
    int heal(int amount);

    void addItem(const Item& item);

    // Removes the item at this position in the inventory (0 is the first item).
    void removeItem(std::size_t index);

    // True when an item with this exact name is in the inventory.
    bool hasItem(const std::string& itemName) const;

    const std::vector<Item>& getInventory() const;

    // The journal pages the player has collected. The first version lets
    // the game add a page, the second one is for reading only.
    Journal& getJournal();
    const Journal& getJournal() const;

    // Adds up the gold value of every treasure in the inventory.
    // Potions and weapons do not count.
    int getTreasureValue() const;

    // Prints health, attack and everything in the inventory.
    void printStatus() const;

private:
    std::string m_name;
    Background m_background;
    int m_health;
    int m_maxHealth;
    int m_baseAttack;
    int m_row;
    int m_col;
    int m_moveCount;
    std::vector<Item> m_inventory;
    Journal m_journal;
};
