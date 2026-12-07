#include "Player.h"

#include <iostream>

Player::Player(const std::string& name, Background background)
    : m_name(name), m_background(background), m_health(30), m_maxHealth(30), m_baseAttack(4),
      m_row(0), m_col(0), m_moveCount(0)
{
    // Everyone starts from the same numbers, then the background changes one thing.
    if (background == Background::Diver)
    {
        // Divers are used to the cold and the pressure, so they have more health.
        m_maxHealth = 36;
        m_health = 36;
    }
    else if (background == Background::Guard)
    {
        // Guards are trained to fight, so they hit harder.
        m_baseAttack = 5;
    }
    else
    {
        // Smugglers always carry something for emergencies.
        m_inventory.push_back(Item("Small Potion", ItemType::Potion, 10));
    }
}

const std::string& Player::getName() const
{
    return m_name;
}

Background Player::getBackground() const
{
    return m_background;
}

std::string Player::getBackgroundName() const
{
    if (m_background == Background::Diver)
    {
        return "Diver";
    }

    if (m_background == Background::Guard)
    {
        return "Guard";
    }

    return "Smuggler";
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

void Player::addAttackBonus(int amount)
{
    m_baseAttack += amount;
}

void Player::setPosition(int row, int col)
{
    m_row = row;
    m_col = col;
}

void Player::countMove()
{
    ++m_moveCount;
}

int Player::getMoveCount() const
{
    return m_moveCount;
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

Journal& Player::getJournal()
{
    return m_journal;
}

const Journal& Player::getJournal() const
{
    return m_journal;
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
    std::cout << "\n--- " << m_name << " the " << getBackgroundName() << " ---\n";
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
