#pragma once

#include "Item.h"

#include <istream>
#include <ostream>
#include <string>
#include <vector>

// Something an enemy may leave behind when it is defeated, and the chance
// out of 100 that it does.
struct EnemyDrop
{
    Item item;
    int chance;
};

// What makes one kind of enemy fight differently from the others.
enum class EnemyTrait
{
    None,
    Quick,
    Armored,
    Draining,
    Enraged
};

// A creature that guards a room and fights the player. Each enemy has one
// trait, and the enemy itself knows what that trait changes. Combat only
// has to ask.
class Enemy
{
public:
    Enemy(const std::string& name, int health, int attackPower, EnemyTrait trait);

    const std::string& getName() const;
    int getHealth() const;
    int getMaxHealth() const;
    EnemyTrait getTrait() const;
    bool isAlive() const;

    // One sentence that warns the player what this enemy does.
    // Empty when the enemy has no trait.
    std::string getTraitDescription() const;

    // The attack power for its next hit. An enraged enemy hits harder
    // once its health is down to half or less.
    int getAttackPower() const;

    // True when an Enraged enemy has been hurt enough for its bonus to count.
    bool isEnraged() const;

    // Extra chance, out of 100, that an attack against this enemy misses.
    // It is 0 for every enemy that is not Quick.
    int getDodgeChance() const;

    // Lowers health by the amount given and returns the damage that got
    // through. An Armored enemy blocks part of every hit. Health never
    // drops below zero.
    int takeDamage(int amount);

    // Called after this enemy lands a hit. A Draining enemy heals itself.
    // Returns how much health it got back, which is 0 for other enemies.
    int drainHealth();

    // Gives the enemy something to leave behind when it is defeated.
    // The chance is out of 100, so 100 means it always drops.
    void addDrop(const Item& item, int chance);

    // Rolls for every drop and returns the items that fell. The list is
    // emptied afterwards, so an enemy can never drop its items twice.
    std::vector<Item> rollDrops();

    // Writes the enemy's health to the save file. Nothing else about an
    // enemy changes during a run.
    void save(std::ostream& out) const;

    // Reads back what save wrote. Returns false when the file is damaged
    // or the lines belong to a different enemy.
    bool load(std::istream& in);

private:
    std::string m_name;
    int m_health;
    int m_maxHealth;
    int m_attackPower;
    EnemyTrait m_trait;
    std::vector<EnemyDrop> m_drops;
};
