#pragma once

#include "Enemy.h"
#include "Player.h"

// How a fight ended. Game uses it to decide what happens next.
enum class FightResult
{
    PlayerWon,
    PlayerLost,
    PlayerRan
};

// One fight between the player and one enemy. It shows the fight menu and
// takes turns until someone is defeated or the player runs.
class Combat
{
public:
    // Both are references, so the fight changes the real player and the
    // real enemy and not copies of them.
    Combat(Player& player, Enemy& enemy);

    // Runs the whole fight and returns how it ended.
    FightResult run();

private:
    // Prints both health totals and the three fight choices.
    void showStatus() const;

    // One attack by the player against the enemy.
    void playerAttack();

    // One attack by the enemy against the player.
    void enemyAttack();

    // Works out the damage for one hit: the attack power give or take 1,
    // and never less than 1.
    int rollDamage(int attackPower) const;

    Player& m_player;
    Enemy& m_enemy;
};
