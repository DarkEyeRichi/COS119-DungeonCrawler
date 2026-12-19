#include "Ending.h"

#include "Dungeon.h"
#include "Input.h"
#include "Item.h"

#include <cstddef>
#include <iostream>
#include <vector>

// Returns where the crown is in the inventory. The answer is the size of
// the inventory when the player is not carrying it.
static std::size_t findCrown(const Player& player)
{
    const std::vector<Item>& inventory = player.getInventory();

    for (std::size_t i = 0; i < inventory.size(); ++i)
    {
        if (inventory[i].getName() == CROWN_NAME)
        {
            return i;
        }
    }

    return inventory.size();
}

Ending EndingScene::chooseWinEnding(Player& player)
{
    const Journal& journal = player.getJournal();

    std::cout << "\n*** You lift the " << CROWN_NAME << " out of the black water. ***\n";

    // Without the whole journal the player does not know the story, so
    // there is nothing to decide.
    if (journal.getPagesFound() < journal.getTotalPages())
    {
        return Ending::CrownTaken;
    }

    std::size_t crownIndex = findCrown(player);

    // This function is only called when the crown was picked up, but the
    // check keeps the next lines from reading past the end of the inventory.
    if (crownIndex == player.getInventory().size())
    {
        return Ending::CrownTaken;
    }

    int crownValue = player.getInventory()[crownIndex].getValue();

    std::cout << "\nYou have read the whole journal. The Warden opened the Tide Gate himself\n";
    std::cout << "and stayed down here rather than let this crown leave the vault.\n";
    std::cout << "1. Keep the crown      - it adds " << crownValue << " gold to your score\n";
    std::cout << "2. Give the crown back - lower it into the water where he kept it.\n";
    std::cout << "                         It will not count for your score.\n";

    int choice = Input::readChoice("Choose what to do with the crown", 1, 2);

    if (choice == 1)
    {
        return Ending::CrownKept;
    }

    player.removeItem(crownIndex);
    return Ending::CrownReturned;
}

void EndingScene::show(Ending ending, const Player& player)
{
    if (ending == Ending::Fallen)
    {
        std::cout << "\nYou have fallen in the Sunken Vault. Game over.\n";
    }
    else if (ending == Ending::CrownTaken)
    {
        std::cout << "The vault is yours, " << player.getName() << ". You win!\n";
        std::cout << "The journal pages you did not find could have told you whose crown this was.\n";
    }
    else if (ending == Ending::CrownKept)
    {
        std::cout << "\nYou know what it cost him, and you take it anyway. Behind you the Tide\n";
        std::cout << "Gate groans, but nothing follows you up the stairs.\n";
        std::cout << "The vault is yours, " << player.getName() << ". You win!\n";
    }
    else
    {
        std::cout << "\nYou lower the crown back into the black water. The current carries it\n";
        std::cout << "down to where the Warden kept it, and the vault goes quiet for the first\n";
        std::cout << "time since it flooded.\n";
        std::cout << "You climb out with less gold and the whole story, " << player.getName()
                  << ". You win!\n";
    }
}

std::string EndingScene::getTitle(Ending ending)
{
    if (ending == Ending::Fallen)
    {
        return "Lost to the Vault";
    }

    if (ending == Ending::CrownTaken)
    {
        return "The Crown Taker";
    }

    if (ending == Ending::CrownKept)
    {
        return "The Thief Who Knew";
    }

    return "The Warden's Rest";
}
