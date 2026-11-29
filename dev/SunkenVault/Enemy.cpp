#include "Enemy.h"

Enemy::Enemy(const std::string& name, int health, int attackPower)
    : m_name(name), m_health(health), m_attackPower(attackPower)
{
}

const std::string& Enemy::getName() const
{
    return m_name;
}

int Enemy::getHealth() const
{
    return m_health;
}

int Enemy::getAttackPower() const
{
    return m_attackPower;
}

bool Enemy::isAlive() const
{
    return m_health > 0;
}

void Enemy::takeDamage(int amount)
{
    m_health -= amount;

    if (m_health < 0)
    {
        m_health = 0;
    }
}
