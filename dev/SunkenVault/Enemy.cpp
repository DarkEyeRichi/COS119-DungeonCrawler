#include "Enemy.h"

#include "Random.h"
#include "SaveFormat.h"

// The numbers behind each trait. They are in one place so a trait can be
// made stronger or weaker without hunting through the code.
const int QUICK_DODGE_CHANCE = 20;
const int ARMOR_BLOCK = 1;
const int DRAIN_HEAL = 2;
const int ENRAGE_ATTACK_BONUS = 2;

Enemy::Enemy(const std::string& name, int health, int attackPower, EnemyTrait trait)
    : m_name(name), m_health(health), m_maxHealth(health), m_attackPower(attackPower), m_trait(trait)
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

int Enemy::getMaxHealth() const
{
    return m_maxHealth;
}

EnemyTrait Enemy::getTrait() const
{
    return m_trait;
}

bool Enemy::isAlive() const
{
    return m_health > 0;
}

std::string Enemy::getTraitDescription() const
{
    if (m_trait == EnemyTrait::Quick)
    {
        return "It is quick on its feet. Your attacks miss it far more often.";
    }

    if (m_trait == EnemyTrait::Armored)
    {
        return "Rusted armor still covers it. Every hit you land does "
            + std::to_string(ARMOR_BLOCK) + " less damage.";
    }

    if (m_trait == EnemyTrait::Draining)
    {
        return "It feeds on what it bites. Each time it hits you it heals "
            + std::to_string(DRAIN_HEAL) + " health.";
    }

    if (m_trait == EnemyTrait::Enraged)
    {
        return "It fights harder when it is hurt. At half health its attack goes up by "
            + std::to_string(ENRAGE_ATTACK_BONUS) + ".";
    }

    return "";
}

int Enemy::getAttackPower() const
{
    if (isEnraged())
    {
        return m_attackPower + ENRAGE_ATTACK_BONUS;
    }

    return m_attackPower;
}

bool Enemy::isEnraged() const
{
    // Multiplying by 2 checks for "half or less" without dividing, so an
    // odd maximum health does not get rounded.
    return m_trait == EnemyTrait::Enraged && isAlive() && m_health * 2 <= m_maxHealth;
}

int Enemy::getDodgeChance() const
{
    if (m_trait == EnemyTrait::Quick)
    {
        return QUICK_DODGE_CHANCE;
    }

    return 0;
}

int Enemy::takeDamage(int amount)
{
    int damage = amount;

    if (m_trait == EnemyTrait::Armored)
    {
        damage -= ARMOR_BLOCK;

        // Armor can weaken a hit but never cancel it completely.
        if (damage < 1)
        {
            damage = 1;
        }
    }

    m_health -= damage;

    if (m_health < 0)
    {
        m_health = 0;
    }

    return damage;
}

int Enemy::drainHealth()
{
    if (m_trait != EnemyTrait::Draining || !isAlive())
    {
        return 0;
    }

    int healthBefore = m_health;
    m_health += DRAIN_HEAL;

    if (m_health > m_maxHealth)
    {
        m_health = m_maxHealth;
    }

    return m_health - healthBefore;
}

void Enemy::addDrop(const Item& item, int chance)
{
    m_drops.push_back(EnemyDrop{ item, chance });
}

std::vector<Item> Enemy::rollDrops()
{
    std::vector<Item> dropped;

    for (const EnemyDrop& drop : m_drops)
    {
        // A chance of 100 always passes, because the roll is never above 100.
        if (Random::range(1, 100) <= drop.chance)
        {
            dropped.push_back(drop.item);
        }
    }

    m_drops.clear();
    return dropped;
}

void Enemy::save(std::ostream& out) const
{
    // The name is written so load can check it is reading the right enemy.
    SaveFormat::writeText(out, "enemy", m_name);
    SaveFormat::writeNumber(out, "enemyHealth", m_health);
}

bool Enemy::load(std::istream& in)
{
    std::string savedName;

    if (!SaveFormat::readText(in, "enemy", savedName) || savedName != m_name)
    {
        return false;
    }

    // A health of 0 means the enemy was already beaten.
    if (!SaveFormat::readNumber(in, "enemyHealth", 0, m_maxHealth, m_health))
    {
        return false;
    }

    // A beaten enemy already left its drops in its room, and the room saved
    // them. Emptying the list here means it can never drop them again.
    if (!isAlive())
    {
        m_drops.clear();
    }

    return true;
}
