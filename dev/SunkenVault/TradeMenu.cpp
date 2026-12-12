#include "TradeMenu.h"

#include "Input.h"
#include "Item.h"

#include <cstddef>
#include <iostream>
#include <vector>

// How much less a Smuggler pays, and the lowest any price can go.
const int SMUGGLER_DISCOUNT = 10;
const int LOWEST_PRICE = 5;

// The price this player pays for something with the base price given.
static int getPrice(const Player& player, int basePrice)
{
    int price = basePrice;

    // The ghost goes easy on its own kind.
    if (player.getBackground() == Background::Smuggler)
    {
        price -= SMUGGLER_DISCOUNT;
    }

    if (price < LOWEST_PRICE)
    {
        price = LOWEST_PRICE;
    }

    return price;
}

// Prints everything the trader still has, with the price for this player.
static void showOffers(const Player& player, const Trader& trader)
{
    const std::vector<TradeOffer>& offers = trader.getOffers();

    std::cout << "\nFor sale:\n";

    for (std::size_t i = 0; i < offers.size(); ++i)
    {
        std::cout << (i + 1) << ". " << offers[i].item.getDescription()
                  << " - for a treasure worth " << getPrice(player, offers[i].price) << " gold or more\n";
    }

    std::cout << "0. Leave\n";
    std::cout << "You are carrying " << player.getTreasureValue() << " gold in treasure. "
              << "Treasure you trade away no longer counts toward your score.\n";
}

// Returns the inventory positions of every treasure worth enough to pay
// the price. The list is empty when the player cannot afford it.
static std::vector<std::size_t> findPayableTreasures(const Player& player, int price)
{
    const std::vector<Item>& inventory = player.getInventory();
    std::vector<std::size_t> payable;

    for (std::size_t i = 0; i < inventory.size(); ++i)
    {
        if (inventory[i].getType() == ItemType::Treasure && inventory[i].getValue() >= price)
        {
            payable.push_back(i);
        }
    }

    return payable;
}

// Lists the treasures that can pay and returns the player's choice.
// 0 means the player cancelled.
static int choosePayment(const Player& player, const std::vector<std::size_t>& payable)
{
    const std::vector<Item>& inventory = player.getInventory();

    std::cout << "\nWhich treasure will you hand over?\n";

    for (std::size_t i = 0; i < payable.size(); ++i)
    {
        std::cout << (i + 1) << ". " << inventory[payable[i]].getDescription() << "\n";
    }

    std::cout << "0. Cancel\n";

    return Input::readChoice("Choose a treasure", 0, static_cast<int>(payable.size()));
}

// Swaps one treasure from the inventory for one of the trader's offers.
static void completeTrade(Player& player, Trader& trader, std::size_t offerIndex, std::size_t inventoryIndex)
{
    // Copy the treasure before removing it, the same way the Use item
    // menu does, because a reference into the inventory stops being valid.
    Item payment = player.getInventory()[inventoryIndex];
    Item bought = trader.sell(offerIndex);

    player.removeItem(inventoryIndex);
    player.addItem(bought);

    std::cout << "\nThe ghost takes the " << payment.getName() << " and slides the "
              << bought.getName() << " across the crate.\n";
    std::cout << "You received: " << bought.getDescription() << "\n";
}

void TradeMenu::run(Player& player, Trader& trader)
{
    std::cout << "\nThe ghost spreads its goods out on a crate.\n";
    std::cout << "\"Treasure for goods,\" it whispers. \"One piece for one item. No change.\"\n";

    if (player.getBackground() == Background::Smuggler)
    {
        std::cout << "It looks you over. \"One of us. I will ask less from you.\"\n";
    }

    while (trader.hasOffers())
    {
        showOffers(player, trader);

        int offerCount = static_cast<int>(trader.getOffers().size());
        int choice = Input::readChoice("Choose something to buy", 0, offerCount);

        if (choice == 0)
        {
            return;
        }

        // The menu starts at 1 but the vector starts at 0.
        std::size_t offerIndex = static_cast<std::size_t>(choice - 1);
        int price = getPrice(player, trader.getOffers()[offerIndex].price);

        std::vector<std::size_t> payable = findPayableTreasures(player, price);

        if (payable.empty())
        {
            std::cout << "\nThe ghost shakes its head. You have no single treasure worth " << price << " gold or more.\n";
        }
        else
        {
            int payChoice = choosePayment(player, payable);

            if (payChoice != 0)
            {
                completeTrade(player, trader, offerIndex, payable[static_cast<std::size_t>(payChoice - 1)]);
            }
        }
    }

    std::cout << "\nThe ghost has nothing left to sell. It fades back into the crates.\n";
}
