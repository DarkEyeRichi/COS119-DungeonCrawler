#pragma once

#include "Item.h"

#include <string>
#include <vector>

// The character the user controls: health, attack, position and inventory.
class Player
{
public:
    Player(const std::string& name);

    const std::string& getName() const;
    int getHealth() const;
    int getMaxHealth() const;
    int getRow() const;
    int getCol() const;
    bool isAlive() const;

    // Base attack plus the bonus from the best weapon being carried.
    int getAttackPower() const;

    void setPosition(int row, int col);

    // Lowers health by the amount given. Health never drops below zero.
    void takeDamage(int amount);

    void addItem(const Item& item);
    const std::vector<Item>& getInventory() const;

    // Prints health, attack and everything in the inventory.
    void printStatus() const;

private:
    std::string m_name;
    int m_health;
    int m_maxHealth;
    int m_baseAttack;
    int m_row;
    int m_col;
    std::vector<Item> m_inventory;
};
