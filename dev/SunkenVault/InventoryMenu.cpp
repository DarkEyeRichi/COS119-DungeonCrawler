#include "InventoryMenu.h"

#include "Input.h"
#include "Item.h"

#include <iostream>
#include <string>
#include <vector>

bool InventoryMenu::useItem(Player& player)
{
    const std::vector<Item>& inventory = player.getInventory();

    // Potions are the only items the player uses by hand. This remembers
    // where each one sits in the inventory, because the first choice on the
    // screen can be the fifth item being carried.
    std::vector<std::size_t> potionPositions;

    for (std::size_t i = 0; i < inventory.size(); ++i)
    {
        if (inventory[i].getType() == ItemType::Potion)
        {
            potionPositions.push_back(i);
        }
    }

    if (potionPositions.empty())
    {
        std::cout << "\nYou have no potions to use. Your best weapon is used automatically,\n";
        std::cout << "and treasure only counts for your score.\n";
        return false;
    }

    std::cout << "\nWhich item do you want to use?\n";

    for (std::size_t i = 0; i < potionPositions.size(); ++i)
    {
        std::cout << (i + 1) << ". " << inventory[potionPositions[i]].getDescription() << "\n";
    }

    std::cout << "0. Cancel\n";

    int choice = Input::readChoice("Choose an item", 0, static_cast<int>(potionPositions.size()));

    if (choice == 0)
    {
        return false;
    }

    // The menu starts at 1 but the vector starts at 0.
    std::size_t index = potionPositions[choice - 1];

    // Copy the item before changing the inventory. A reference into the
    // vector would stop being valid once the item is removed.
    Item potion = inventory[index];

    if (player.getHealth() == player.getMaxHealth())
    {
        std::cout << "\nYou are already at full health, so you keep the " << potion.getName() << ".\n";
        return false;
    }

    int healthRestored = player.heal(potion.getValue());
    player.removeItem(index);

    std::cout << "\nYou drink the " << potion.getName() << " and recover " << healthRestored
              << " health. Health: " << player.getHealth() << "/" << player.getMaxHealth() << "\n";
    return true;
}
