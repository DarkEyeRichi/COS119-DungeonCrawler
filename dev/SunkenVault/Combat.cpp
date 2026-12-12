#include "Combat.h"

#include "Input.h"
#include "InventoryMenu.h"
#include "Random.h"

#include <iostream>
#include <string>

// Chances out of 100 for the rolls made on every attack. They are named
// here so the balance of a fight can be changed in one place.
const int BASE_MISS_CHANCE = 10;
const int PLAYER_CRITICAL_CHANCE = 15;
const int ENEMY_CRITICAL_CHANCE = 10;

// A critical hit multiplies the damage by this.
const int CRITICAL_MULTIPLIER = 2;

Combat::Combat(Player& player, Enemy& enemy)
    : m_player(player), m_enemy(enemy)
{
}

FightResult Combat::run()
{
    showOpening();

    while (m_player.isAlive() && m_enemy.isAlive())
    {
        showStatus();

        int choice = Input::readChoice("Choose an action", 1, 3);

        if (choice == 3)
        {
            std::cout << "\nYou break away from the fight.\n";
            return FightResult::PlayerRan;
        }

        // Attacking always uses the turn. Use item only uses it when a
        // potion was actually drunk, so cancelling costs nothing.
        bool turnUsed = true;

        if (choice == 1)
        {
            playerAttack();
        }
        else
        {
            turnUsed = InventoryMenu::useItem(m_player);
        }

        // The enemy only answers if the turn was used and it is still standing.
        if (turnUsed && m_enemy.isAlive())
        {
            enemyAttack();
        }
    }

    // The loop ends when one side is out of health.
    if (m_player.isAlive())
    {
        std::cout << "The " << m_enemy.getName() << " collapses. You won the fight!\n";
        return FightResult::PlayerWon;
    }

    return FightResult::PlayerLost;
}

void Combat::showOpening() const
{
    std::cout << "\n*** The " << m_enemy.getName() << " attacks! ***\n";

    // Warn the player about what this kind of enemy does before the first turn.
    std::string traitDescription = m_enemy.getTraitDescription();

    if (!traitDescription.empty())
    {
        std::cout << traitDescription << "\n";
    }
}

void Combat::showStatus() const
{
    std::cout << "\nYour health: " << m_player.getHealth() << "/" << m_player.getMaxHealth()
              << "   " << m_enemy.getName() << " health: " << m_enemy.getHealth()
              << "/" << m_enemy.getMaxHealth() << "\n";
    std::cout << "1. Attack\n";
    std::cout << "2. Use item\n";
    std::cout << "3. Run back the way you came\n";
}

void Combat::playerAttack()
{
    // Every attack can miss. A quick enemy adds its dodge chance on top,
    // and other enemies add 0.
    int dodgeChance = m_enemy.getDodgeChance();
    AttackRoll roll = rollAttack(m_player.getAttackPower(), BASE_MISS_CHANCE + dodgeChance, PLAYER_CRITICAL_CHANCE);

    if (!roll.hit)
    {
        showPlayerMiss();
        return;
    }

    bool wasEnraged = m_enemy.isEnraged();

    // The enemy decides how much of the hit gets through its armor.
    int damageDealt = m_enemy.takeDamage(roll.damage);

    if (roll.critical)
    {
        std::cout << "\nCritical hit! You strike the " << m_enemy.getName() << " for " << damageDealt << " damage.";
    }
    else
    {
        std::cout << "\nYou hit the " << m_enemy.getName() << " for " << damageDealt << " damage.";
    }

    if (damageDealt < roll.damage)
    {
        std::cout << " Its armor blocks " << (roll.damage - damageDealt) << ".";
    }

    std::cout << "\n";

    // Tell the player the moment the enemy crosses into its stronger state.
    if (!wasEnraged && m_enemy.isEnraged())
    {
        std::cout << "The " << m_enemy.getName() << " roars. It is badly hurt and hits harder now!\n";
    }
}

void Combat::showPlayerMiss() const
{
    // A quick enemy gets the credit for the miss. Against the others the
    // player simply missed.
    if (m_enemy.getDodgeChance() > 0)
    {
        std::cout << "\nThe " << m_enemy.getName() << " darts aside. Your attack misses.\n";
    }
    else
    {
        std::cout << "\nYou swing at the " << m_enemy.getName() << " and miss.\n";
    }
}

void Combat::enemyAttack()
{
    AttackRoll roll = rollAttack(m_enemy.getAttackPower(), BASE_MISS_CHANCE, ENEMY_CRITICAL_CHANCE);

    if (!roll.hit)
    {
        std::cout << "The " << m_enemy.getName() << " lunges at you and misses.\n";
        return;
    }

    m_player.takeDamage(roll.damage);

    if (roll.critical)
    {
        std::cout << "Critical hit! The " << m_enemy.getName() << " hits you for " << roll.damage << " damage.\n";
    }
    else
    {
        std::cout << "The " << m_enemy.getName() << " hits you for " << roll.damage << " damage.\n";
    }

    // Only a hit that lands can feed a draining enemy.
    int healthDrained = m_enemy.drainHealth();

    if (healthDrained > 0)
    {
        std::cout << "It feeds on the wound and recovers " << healthDrained << " health.\n";
    }
}

AttackRoll Combat::rollAttack(int attackPower, int missChance, int criticalChance) const
{
    AttackRoll roll;
    roll.hit = false;
    roll.critical = false;
    roll.damage = 0;

    // Random::range(1, 100) is like rolling a 100-sided die. With a miss
    // chance of 10, the rolls 1 to 10 are misses and 11 to 100 are hits.
    if (Random::range(1, 100) <= missChance)
    {
        return roll;
    }

    roll.hit = true;
    roll.damage = rollDamage(attackPower);

    if (Random::range(1, 100) <= criticalChance)
    {
        roll.critical = true;
        roll.damage *= CRITICAL_MULTIPLIER;
    }

    return roll;
}

int Combat::rollDamage(int attackPower) const
{
    int damage = Random::range(attackPower - 1, attackPower + 1);

    // A very weak attacker could roll 0, and a hit should always do something.
    if (damage < 1)
    {
        damage = 1;
    }

    return damage;
}
