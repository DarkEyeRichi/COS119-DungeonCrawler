#include "Combat.h"

#include "Input.h"
#include "InventoryMenu.h"
#include "Random.h"

#include <iostream>

Combat::Combat(Player& player, Enemy& enemy)
    : m_player(player), m_enemy(enemy)
{
}

FightResult Combat::run()
{
    std::cout << "\n*** The " << m_enemy.getName() << " attacks! ***\n";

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
              << "   " << m_enemy.getName() << " health: " << m_enemy.getHealth() << "\n";
    std::cout << "1. Attack\n";
    std::cout << "2. Use item\n";
    std::cout << "3. Run back the way you came\n";
}

void Combat::playerAttack()
{
    int damageDealt = rollDamage(m_player.getAttackPower());
    m_enemy.takeDamage(damageDealt);
    std::cout << "\nYou hit the " << m_enemy.getName() << " for " << damageDealt << " damage.\n";
}

void Combat::enemyAttack()
{
    int damageTaken = rollDamage(m_enemy.getAttackPower());
    m_player.takeDamage(damageTaken);
    std::cout << "The " << m_enemy.getName() << " hits you for " << damageTaken << " damage.\n";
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
