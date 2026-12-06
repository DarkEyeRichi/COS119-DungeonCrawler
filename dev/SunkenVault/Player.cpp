#include "Player.h"

#include <iostream>

Player::Player(const std::string& name)
    : m_name(name), m_health(30), m_maxHealth(30), m_baseAttack(4), m_row(0), m_col(0)
{
}

const std::string& Player::getName() const
{
    return m_name;
}

int Player::getHealth() const
{
    return m_health;
}

int Player::getMaxHealth() const
{
    return m_maxHealth;
}

int Player::getRow() const
{
    return m_row;
}

int Player::getCol() const
{
    return m_col;
}

bool Player::isAlive() const
{
    return m_health > 0;
}

int Player::getAttackPower() const
{
    // Only the strongest weapon counts, so carrying two swords does not stack.
    int bestWeaponBonus = 0;

    for (const Item& item : m_inventory)
    {
        if (item.getType() == ItemType::Weapon && item.getValue() > bestWeaponBonus)
        {
            bestWeaponBonus = item.getValue();
        }
    }

    return m_baseAttack + bestWeaponBonus;
}

void Player::setPosition(int row, int col)
{
    m_row = row;
    m_col = col;
}

void Player::takeDamage(int amount)
{
    m_health -= amount;

    if (m_health < 0)
    {
        m_health = 0;
    }
}

int Player::heal(int amount)
{
    int healthBefore = m_health;

    m_health += amount;

    if (m_health > m_maxHealth)
    {
        m_health = m_maxHealth;
    }

    return m_health - healthBefore;
}

void Player::addItem(const Item& item)
{
    m_inventory.push_back(item);
}

void Player::removeItem(std::size_t index)
{
    // Ignore positions that are not in the inventory.
    if (index < m_inventory.size())
    {
        m_inventory.erase(m_inventory.begin() + index);
    }
}

bool Player::hasItem(const std::string& itemName) const
{
    for (const Item& item : m_inventory)
    {
        if (item.getName() == itemName)
        {
            return true;
        }
    }

    return false;
}

const std::vector<Item>& Player::getInventory() const
{
    return m_inventory;
}

int Player::getTreasureValue() const
{
    int total = 0;

    for (const Item& item : m_inventory)
    {
        if (item.getType() == ItemType::Treasure)
        {
            total += item.getValue();
        }
    }

    return total;
}

void Player::printStatus() const
{
    std::cout << "\n--- " << m_name << " ---\n";
    std::cout << "Health: " << m_health << "/" << m_maxHealth << "\n";
    std::cout << "Attack: " << getAttackPower() << "\n";
    std::cout << "Inventory:\n";

    if (m_inventory.empty())
    {
        std::cout << "  (empty)\n";
        return;
    }

    for (std::size_t i = 0; i < m_inventory.size(); ++i)
    {
        std::cout << "  " << (i + 1) << ". " << m_inventory[i].getDescription() << "\n";
    }
}
