#pragma once

#include "Player.h"
#include "Trader.h"

// The conversation with the smuggler's ghost. The Trader class keeps the
// list of what is for sale, and this menu lets the player buy from it.
namespace TradeMenu
{
    // Keeps offering the trader's goods until the player leaves or there
    // is nothing left to sell.
    void run(Player& player, Trader& trader);
}
