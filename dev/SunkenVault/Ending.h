#pragma once

#include "Player.h"

#include <string>

// The ways a run can end.
enum class Ending
{
    Fallen,
    CrownTaken,
    CrownKept,
    CrownReturned
};

// The last scene of a run: which ending it is and the text that goes with it.
namespace EndingScene
{
    // Called when the player has lifted the crown. A player who found every
    // journal page knows whose crown it is and gets to choose what to do
    // with it. Giving it back takes it out of the inventory, so it no
    // longer counts for the score.
    Ending chooseWinEnding(Player& player);

    // Prints the last lines of the story for this ending.
    void show(Ending ending, const Player& player);

    // The short name of the ending, shown in the run summary.
    std::string getTitle(Ending ending);
}
