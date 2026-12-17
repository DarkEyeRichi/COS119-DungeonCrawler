#pragma once

#include "Player.h"

// The Use item menu. It is in its own file because two places need it:
// the game menu and the fight menu.
namespace InventoryMenu
{
    // Lists the potions the player is carrying and lets them drink one.
    // Returns true only when a potion was actually drunk.
    bool useItem(Player& player);
}
