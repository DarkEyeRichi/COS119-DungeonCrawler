#include "Combat.h"

#include "Input.h"
#include "InventoryMenu.h"
#include "Random.h"

#include <iostream>
#include <string>

Combat::Combat(Player& player, Enemy& enemy)
    : m_player(player), m_enemy(enemy)
{
}

FightResult Combat::run()
{
    std::cout << "\n*** The " << m_enemy.getName() << " attacks! ***\n";

    // Warn the player about what this kind of enemy does before the first turn.
    std::string traitDescription = m_enemy.getTraitDescription();

    if (!traitDescription.empty())
    {
        std::cout << traitDescription << "\n";
    }

    while (m_player.isAlive() && m_enemy.isAlive())
    {
        showStatus();

        int choice = Input::readInt("Choose an action (1-3): ", 1, 3);

        if (choice == 3)
        {
            std::cout << "\nYou break away from the fight.\n";
            return FightResult::PlayerRan;
        }

        if (choice == 2)
        {
            bool drankPotion = InventoryMenu::useItem(m_player);

            if (!drankPotion)
            {
                // Nothing was used, so the turn is not spent. Show the menu again.
                continue;
            }

            // Drinking a potion takes the turn, so the enemy still attacks below.
        }
        else
        {
            playerAttack();

            if (!m_enemy.isAlive())
            {
                std::cout << "The " << m_enemy.getName() << " collapses. You won the fight!\n";
                return FightResult::PlayerWon;
            }
        }

        enemyAttack();
    }

    if (m_player.isAlive())
    {
        return FightResult::PlayerWon;
    }

    return FightResult::PlayerLost;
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
    // A quick enemy can get out of the way. Other enemies have a dodge
    // chance of 0, so this roll never succeeds for them.
    if (Random::range(1, 100) <= m_enemy.getDodgeChance())
    {
        std::cout << "\nThe " << m_enemy.getName() << " darts aside. Your attack misses.\n";
        return;
    }

    bool wasEnraged = m_enemy.isEnraged();

    int damageRolled = rollDamage(m_player.getAttackPower());

    // The enemy decides how much of the hit gets through its armor.
    int damageDealt = m_enemy.takeDamage(damageRolled);

    std::cout << "\nYou hit the " << m_enemy.getName() << " for " << damageDealt << " damage.";

    if (damageDealt < damageRolled)
    {
        std::cout << " Its armor blocks " << (damageRolled - damageDealt) << ".";
    }

    std::cout << "\n";

    // Tell the player the moment the enemy crosses into its stronger state.
    if (!wasEnraged && m_enemy.isEnraged())
    {
        std::cout << "The " << m_enemy.getName() << " roars. It is badly hurt and hits harder now!\n";
    }
}

void Combat::enemyAttack()
{
    int damageTaken = rollDamage(m_enemy.getAttackPower());
    m_player.takeDamage(damageTaken);
    std::cout << "The " << m_enemy.getName() << " hits you for " << damageTaken << " damage.\n";

    int healthDrained = m_enemy.drainHealth();

    if (healthDrained > 0)
    {
        std::cout << "It feeds on the wound and recovers " << healthDrained << " health.\n";
    }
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
