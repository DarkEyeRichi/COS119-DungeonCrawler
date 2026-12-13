#pragma once

#include <string>
#include <vector>

// One difficulty setting for a run. The dungeon adds the two enemy numbers
// to every enemy it creates, and a win pays bonusPerMove gold for every
// move saved.
struct Difficulty
{
    std::string name;
    std::string description;
    int enemyHealthChange;
    int enemyAttackChange;
    int bonusPerMove;
};

namespace DifficultyList
{
    // Every setting, in the order the menu shows them: easier, normal, harder.
    std::vector<Difficulty> getAll();
}
