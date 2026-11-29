#pragma once

#include <string>

// A creature that guards a room and fights the player.
class Enemy
{
public:
    Enemy(const std::string& name, int health, int attackPower);

    const std::string& getName() const;
    int getHealth() const;
    int getAttackPower() const;
    bool isAlive() const;

    // Lowers health by the amount given. Health never drops below zero.
    void takeDamage(int amount);

private:
    std::string m_name;
    int m_health;
    int m_attackPower;
};
