#include "InventoryMenu.h"

#include "Input.h"
#include "Item.h"

#include <iostream>
#include <string>
#include <vector>

bool InventoryMenu::useItem(Player& player)
{
    const std::vector<Item>& inventory = player.getInventory();

    if (inventory.empty())
    {
        std::cout << "\nYour inventory is empty.\n";
        return false;
    }

    std::cout << "\nWhich item do you want to use?\n";

    for (std::size_t i = 0; i < inventory.size(); ++i)
    {
        std::cout << (i + 1) << ". " << inventory[i].getDescription() << "\n";
    }

    std::cout << "0. Cancel\n";

    int itemCount = static_cast<int>(inventory.size());
    int choice = Input::readInt("Choose an item (0-" + std::to_string(itemCount) + "): ", 0, itemCount);

    if (choice == 0)
    {
        return false;
    }

    // The menu starts at 1 but the vector starts at 0.
    std::size_t index = static_cast<std::size_t>(choice - 1);

    // Copy the item before changing the inventory. A reference into the
    // vector would stop being valid once the item is removed.
    Item chosen = inventory[index];

    if (chosen.getType() == ItemType::Potion)
    {
        if (player.getHealth() == player.getMaxHealth())
        {
            std::cout << "\nYou are already at full health, so you keep the " << chosen.getName() << ".\n";
            return false;
        }

        int healthRestored = player.heal(chosen.getValue());
        player.removeItem(index);

        std::cout << "\nYou drink the " << chosen.getName() << " and recover " << healthRestored
                  << " health. Health: " << player.getHealth() << "/" << player.getMaxHealth() << "\n";
        return true;
    }

    if (chosen.getType() == ItemType::Weapon)
    {
        std::cout << "\nThe " << chosen.getName() << " is already in your hand. Your best weapon is used automatically.\n";
    }
    else
    {
        std::cout << "\nThe " << chosen.getName() << " is treasure. It cannot be used.\n";
    }

    return false;
}
