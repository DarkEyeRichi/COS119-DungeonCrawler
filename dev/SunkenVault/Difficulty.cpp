#include "Difficulty.h"

std::vector<Difficulty> DifficultyList::getAll()
{
    std::vector<Difficulty> levels;

    // Each line is: name, what the menu says, change to enemy health, change
    // to enemy attack, gold for every move saved. The text and the numbers
    // for one setting are on the same line so they get changed together.
    levels.push_back(Difficulty{ "Low Tide", "easier: enemies have 3 less health, 1 less attack", -3, -1, 2 });
    levels.push_back(Difficulty{ "Rising Tide", "normal: enemies are at full strength", 0, 0, 3 });
    levels.push_back(Difficulty{ "High Tide", "harder: enemies have 4 more health, 1 more attack", 4, 1, 5 });

    return levels;
}
