#include "Game.h"

#include "Input.h"
#include "Item.h"
#include "Random.h"

#include <iostream>
#include <string>
#include <vector>

// The longest name the player can type. It keeps the menus and the run
// summary on one line.
const std::size_t MAX_NAME_LENGTH = 20;

void Game::run()
{
    bool running = true;

    while (running)
    {
        showTitle();

        if (m_hasBestScore)
        {
            std::cout << "Best score this session: " << m_bestScore << " gold\n";
        }

        std::cout << "1. New Game\n";
        std::cout << "2. How to Play\n";
        std::cout << "3. Quit\n";

        int choice = Input::readInt("Choose an option (1-3): ", 1, 3);

        if (choice == 1)
        {
            playGame();
        }
        else if (choice == 2)
        {
            showHowToPlay();
        }
        else
        {
            running = false;
        }
    }

    std::cout << "\nThanks for playing Sunken Vault!\n";
}

void Game::showTitle() const
{
    std::cout << "\n==========================================\n";
    std::cout << "         S U N K E N   V A U L T\n";
    std::cout << "       A text-based dungeon crawler\n";
    std::cout << "==========================================\n";
}

void Game::showHowToPlay() const
{
    std::cout << "\n--- How to Play ---\n";
    std::cout << "You are exploring a flooded vault one room at a time.\n";
    std::cout << "- Every choice is made by typing the number next to it and pressing Enter.\n";
    std::cout << "- A new game starts by picking a background. Each one changes how you start.\n";
    std::cout << "- Move north, south, east or west to explore. Solid rock blocks some paths.\n";
    std::cout << "- The Move menu shows what lies in each direction before you choose.\n";
    std::cout << "- Some rooms are guarded. You can attack or run back the way you came.\n";
    std::cout << "- Every hit does a little more or less damage, so no two fights go the same way.\n";
    std::cout << "- Pick up items you find. A weapon in your inventory raises your attack.\n";
    std::cout << "- Look around searches the room. It can find hidden treasure, and it spots\n";
    std::cout << "  traps before they go off. Grabbing items without looking first is a risk.\n";
    std::cout << "- Use item lets you drink a potion to recover health, even during a fight.\n";
    std::cout << "- Find the Vault Crown at the bottom of the vault to win.\n";
    std::cout << "- Treasure you are carrying when the run ends is added up as your score.\n";
    std::cout << "- Winning in fewer than 25 moves adds a speed bonus. The end of a run also\n";
    std::cout << "  shows a summary, and the best score of the session is kept on the main menu.\n";
    std::cout << "- Use View map to see where you have been.\n";
    std::cout << "- Some rooms add an extra choice to the menu. The Quiet Shrine grants one\n";
    std::cout << "  blessing per run: full health, +1 attack, or the whole map.\n";
    std::cout << "- A ghost in the Smuggler's Cache trades potions and a better weapon for\n";
    std::cout << "  treasure. Treasure you trade away is not counted in your score.\n";
    std::cout << "- Journal pages are scattered around the vault. Read journal shows the ones\n";
    std::cout << "  you have found. Together they tell how the vault flooded.\n";
    std::cout << "- If your health reaches 0, the run is over.\n";

    Input::waitForEnter();
}

void Game::playGame()
{
    std::string name = Input::readLine("\nWhat is your name, explorer? ", MAX_NAME_LENGTH);
    Background background = chooseBackground();

    Player player(name, background);
    Dungeon dungeon;

    player.setPosition(dungeon.getStartRow(), dungeon.getStartCol());

    Room& startRoom = dungeon.getRoom(player.getRow(), player.getCol());
    startRoom.markVisited();

    std::cout << "\nWelcome, " << player.getName() << " the " << player.getBackgroundName()
              << ". The way out is gone. The only path is deeper.\n";
    describeRoom(startRoom);

    bool playing = true;

    while (playing && player.isAlive())
    {
        // A reference, so changes (like picking up items) affect the real room.
        Room& currentRoom = dungeon.getRoom(player.getRow(), player.getCol());

        std::cout << "\n=== " << currentRoom.getName() << " ===   Health: "
                  << player.getHealth() << "/" << player.getMaxHealth() << "\n";
        std::cout << "1. Move\n";
        std::cout << "2. Look around\n";
        std::cout << "3. Pick up items\n";
        std::cout << "4. Use item\n";
        std::cout << "5. View character\n";
        std::cout << "6. View map\n";
        std::cout << "7. Read journal\n";

        // Some rooms offer one extra action. It is only listed while it can
        // be used, so the menu never shows a choice that does nothing.
        std::string roomAction = getRoomActionLabel(currentRoom);
        int lastChoice = 7;

        if (!roomAction.empty())
        {
            std::cout << "8. " << roomAction << "\n";
            lastChoice = 8;
        }

        std::cout << "0. Quit to main menu\n";

        int choice = Input::readInt("What will you do? (0-" + std::to_string(lastChoice) + "): ", 0, lastChoice);

        switch (choice)
        {
        case 1:
            movePlayer(player, dungeon);
            break;
        case 2:
            lookAround(currentRoom);
            break;
        case 3:
            pickUpItems(player, currentRoom);
            break;
        case 4:
            useItem(player);
            break;
        case 5:
            player.printStatus();
            break;
        case 6:
            dungeon.printMap(player.getRow(), player.getCol());
            break;
        case 7:
            player.getJournal().print();
            break;
        case 8:
            // readInt only allows 8 when the room has an action to offer.
            useRoomAction(player, dungeon, currentRoom);
            break;
        default:
            // 0 is the only choice left: quit to the main menu.
            if (confirmQuit())
            {
                std::cout << "\nYou leave the vault behind... for now.\n";
                playing = false;
            }
            break;
        }

        // Win condition: the run ends as soon as the crown is in the inventory.
        if (player.hasItem("Vault Crown"))
        {
            std::cout << "\n*** You lift the Vault Crown out of the black water. ***\n";
            std::cout << "The vault is yours, " << player.getName() << ". You win!\n";
            recordScore(showScore(player, dungeon, true));
            Input::waitForEnter();
            playing = false;
        }
    }

    if (!player.isAlive())
    {
        std::cout << "\nYou have fallen in the Sunken Vault. Game over.\n";
        recordScore(showScore(player, dungeon, false));
        Input::waitForEnter();
    }
}

Background Game::chooseBackground() const
{
    // Each line says what the choice changes, so the player is not guessing.
    std::cout << "\nWho were you before you came down here?\n";
    std::cout << "1. Diver    - tougher: 36 health instead of 30\n";
    std::cout << "2. Guard    - stronger: attack 5 instead of 4\n";
    std::cout << "3. Smuggler - prepared: starts with a Small Potion and pays less when trading\n";

    int choice = Input::readInt("Choose a background (1-3): ", 1, 3);

    if (choice == 1)
    {
        return Background::Diver;
    }

    if (choice == 2)
    {
        return Background::Guard;
    }

    return Background::Smuggler;
}

int Game::showScore(const Player& player, const Dungeon& dungeon, bool won) const
{
    // A win in fewer moves than this earns a bonus for every move saved.
    const int bonusMoveLimit = 25;
    const int bonusPerMove = 3;

    std::cout << "\n--- Final score ---\n";

    bool carryingTreasure = false;

    for (const Item& item : player.getInventory())
    {
        if (item.getType() == ItemType::Treasure)
        {
            std::cout << "  " << item.getName() << ": " << item.getValue() << " gold\n";
            carryingTreasure = true;
        }
    }

    if (!carryingTreasure)
    {
        std::cout << "  No treasure carried.\n";
    }

    int treasure = player.getTreasureValue();
    int speedBonus = 0;

    // Only a win earns the bonus. A defeat keeps the treasure score and nothing more.
    if (won && player.getMoveCount() < bonusMoveLimit)
    {
        speedBonus = (bonusMoveLimit - player.getMoveCount()) * bonusPerMove;
    }

    int total = treasure + speedBonus;

    std::cout << "Treasure: " << treasure << " gold\n";

    if (won)
    {
        std::cout << "Speed bonus: " << speedBonus << " gold (" << bonusPerMove
                  << " for every move under " << bonusMoveLimit << ")\n";
    }

    std::cout << "Total: " << total << " gold\n";

    std::cout << "\n--- Run summary ---\n";
    std::cout << "Background: " << player.getBackgroundName() << "\n";
    std::cout << "Rooms explored: " << dungeon.countVisitedRooms() << " of " << dungeon.countRooms() << "\n";
    std::cout << "Enemies beaten: " << dungeon.countDefeatedEnemies() << " of " << dungeon.countEnemies() << "\n";
    std::cout << "Moves taken: " << player.getMoveCount() << "\n";
    std::cout << "Journal pages found: " << player.getJournal().getPagesFound() << " of "
              << player.getJournal().getTotalPages() << "\n";

    return total;
}

void Game::recordScore(int score)
{
    if (!m_hasBestScore)
    {
        m_bestScore = score;
        m_hasBestScore = true;
        std::cout << "First finished run this session. The score to beat is " << m_bestScore << " gold.\n";
    }
    else if (score > m_bestScore)
    {
        std::cout << "New best score this session! The old best was " << m_bestScore << " gold.\n";
        m_bestScore = score;
    }
    else
    {
        std::cout << "Best score this session: " << m_bestScore << " gold.\n";
    }
}

bool Game::confirmQuit() const
{
    // There is no save file yet, so quitting throws the whole run away.
    // Asking first means one wrong key at the game menu cannot do that.
    std::cout << "\nQuit to the main menu? Your progress in this run will be lost.\n";
    std::cout << "1. Yes, quit\n";
    std::cout << "2. No, keep playing\n";

    int choice = Input::readInt("Choose an option (1-2): ", 1, 2);
    return choice == 1;
}

void Game::describeRoom(const Room& room) const
{
    std::cout << "\n[" << room.getName() << "]\n";
    std::cout << room.getDescription() << "\n";

    if (room.hasLivingEnemy())
    {
        std::cout << "A " << room.getEnemy()->getName() << " is here!\n";
    }

    if (room.hasItems())
    {
        std::cout << "On the floor you see:\n";

        for (const Item& item : room.getItems())
        {
            std::cout << "  - " << item.getDescription() << "\n";
        }
    }

    if (room.getFeature() == RoomFeature::Shrine)
    {
        if (room.isFeatureUsed())
        {
            std::cout << "The shrine is silent. It has already answered you.\n";
        }
        else
        {
            std::cout << "The altar feels like it is waiting. You could pray here.\n";
        }
    }

    if (room.getFeature() == RoomFeature::Trader)
    {
        if (room.isFeatureUsed())
        {
            std::cout << "The smuggler's ghost has nothing left to sell and ignores you.\n";
        }
        else
        {
            std::cout << "The ghost of a smuggler sits on a crate with a few goods. It looks willing to trade.\n";
        }
    }
}

std::string Game::getRoomActionLabel(const Room& room) const
{
    // A feature that has been used up is not offered again.
    if (room.isFeatureUsed())
    {
        return "";
    }

    if (room.getFeature() == RoomFeature::Shrine)
    {
        return "Pray at the shrine";
    }

    if (room.getFeature() == RoomFeature::Trader)
    {
        return "Trade with the smuggler's ghost";
    }

    return "";
}

void Game::useRoomAction(Player& player, Dungeon& dungeon, Room& room)
{
    if (room.getFeature() == RoomFeature::Shrine)
    {
        prayAtShrine(player, dungeon, room);
    }
    else if (room.getFeature() == RoomFeature::Trader)
    {
        tradeWithGhost(player, dungeon.getTrader(), room);
    }
}

int Game::getTradePrice(const Player& player, int basePrice) const
{
    int price = basePrice;

    // The ghost goes easy on its own kind.
    if (player.getBackground() == Background::Smuggler)
    {
        price -= 10;
    }

    if (price < 5)
    {
        price = 5;
    }

    return price;
}

void Game::tradeWithGhost(Player& player, Trader& trader, Room& room)
{
    std::cout << "\nThe ghost spreads its goods out on a crate.\n";
    std::cout << "\"Treasure for goods,\" it whispers. \"One piece for one item. No change.\"\n";

    if (player.getBackground() == Background::Smuggler)
    {
        std::cout << "It looks you over. \"One of us. I will ask less from you.\"\n";
    }

    bool trading = true;

    while (trading && trader.hasOffers())
    {
        const std::vector<TradeOffer>& offers = trader.getOffers();
        int offerCount = static_cast<int>(offers.size());

        std::cout << "\nFor sale:\n";

        for (int i = 0; i < offerCount; ++i)
        {
            std::cout << (i + 1) << ". " << offers[i].item.getDescription()
                      << " - for a treasure worth " << getTradePrice(player, offers[i].price) << " gold or more\n";
        }

        std::cout << "0. Leave\n";
        std::cout << "You are carrying " << player.getTreasureValue() << " gold in treasure. "
                  << "Treasure you trade away no longer counts toward your score.\n";

        int choice = Input::readInt("Choose something to buy (0-" + std::to_string(offerCount) + "): ", 0, offerCount);

        if (choice == 0)
        {
            trading = false;
            continue;
        }

        // The menu starts at 1 but the vector starts at 0.
        std::size_t offerIndex = static_cast<std::size_t>(choice - 1);
        int price = getTradePrice(player, offers[offerIndex].price);

        // Collect the inventory positions of every treasure worth enough to pay with.
        const std::vector<Item>& inventory = player.getInventory();
        std::vector<std::size_t> payable;

        for (std::size_t i = 0; i < inventory.size(); ++i)
        {
            if (inventory[i].getType() == ItemType::Treasure && inventory[i].getValue() >= price)
            {
                payable.push_back(i);
            }
        }

        if (payable.empty())
        {
            std::cout << "\nThe ghost shakes its head. You have no single treasure worth " << price << " gold or more.\n";
            continue;
        }

        std::cout << "\nWhich treasure will you hand over?\n";

        for (std::size_t i = 0; i < payable.size(); ++i)
        {
            std::cout << (i + 1) << ". " << inventory[payable[i]].getDescription() << "\n";
        }

        std::cout << "0. Cancel\n";

        int payableCount = static_cast<int>(payable.size());
        int payChoice = Input::readInt("Choose a treasure (0-" + std::to_string(payableCount) + "): ", 0, payableCount);

        if (payChoice == 0)
        {
            continue;
        }

        std::size_t inventoryIndex = payable[static_cast<std::size_t>(payChoice - 1)];

        // Copy the treasure before removing it, the same way useItem does,
        // because the reference into the inventory stops being valid.
        Item payment = inventory[inventoryIndex];
        Item bought = trader.sell(offerIndex);

        player.removeItem(inventoryIndex);
        player.addItem(bought);

        std::cout << "\nThe ghost takes the " << payment.getName() << " and slides the "
                  << bought.getName() << " across the crate.\n";
        std::cout << "You received: " << bought.getDescription() << "\n";
    }

    if (!trader.hasOffers())
    {
        std::cout << "\nThe ghost has nothing left to sell. It fades back into the crates.\n";
        room.markFeatureUsed();
    }
}

void Game::prayAtShrine(Player& player, Dungeon& dungeon, Room& room)
{
    std::cout << "\nYou kneel at the altar. The carved eye seems to open a little.\n";
    std::cout << "The shrine will answer one prayer in this run, and only one.\n";
    std::cout << "1. Mend my wounds  - restore all health (you have "
              << player.getHealth() << "/" << player.getMaxHealth() << ")\n";
    std::cout << "2. Steady my arm   - +1 attack for the rest of the run (you have "
              << player.getAttackPower() << ")\n";
    std::cout << "3. Show me the way - reveal every room on the map\n";
    std::cout << "4. Not yet         - leave and come back later\n";

    int choice = Input::readInt("Choose a blessing (1-4): ", 1, 4);

    if (choice == 4)
    {
        std::cout << "\nYou stand up. The shrine keeps waiting.\n";
        return;
    }

    if (choice == 1)
    {
        if (player.getHealth() == player.getMaxHealth())
        {
            // Same rule as potions: a heal is never wasted on full health.
            std::cout << "\nYou are not hurt, so the shrine keeps its blessing for now.\n";
            return;
        }

        int healthRestored = player.heal(player.getMaxHealth());
        std::cout << "\nWarmth spreads through you. You recover " << healthRestored
                  << " health. Health: " << player.getHealth() << "/" << player.getMaxHealth() << "\n";
    }
    else if (choice == 2)
    {
        player.addAttackBonus(1);
        std::cout << "\nYour grip steadies. Your attack is now " << player.getAttackPower() << ".\n";
    }
    else
    {
        dungeon.revealAll();
        std::cout << "\nFor a moment you see the whole vault at once. Every room is now on your map.\n";
    }

    room.markFeatureUsed();
    std::cout << "The carved eye closes. The shrine will not answer again.\n";
}

void Game::lookAround(Room& room)
{
    describeRoom(room);

    bool foundSomething = false;

    if (room.hasArmedTrap())
    {
        std::cout << "\nYou look closer and spot a trap: " << room.getTrapDescription() << ".\n";
        std::cout << "You make it safe before touching anything.\n";
        room.disarmTrap();
        foundSomething = true;
    }

    if (room.hasHiddenItems())
    {
        std::vector<Item> found = room.revealHiddenItems();

        std::cout << "\nYou search the room and find something hidden:\n";

        for (const Item& item : found)
        {
            std::cout << "  - " << item.getDescription() << "\n";
        }

        std::cout << "Use Pick up items to take it.\n";
        foundSomething = true;
    }

    if (!foundSomething)
    {
        std::cout << "\nYou search the room and find nothing hidden.\n";
    }
}

void Game::movePlayer(Player& player, Dungeon& dungeon)
{
    int row = player.getRow();
    int col = player.getCol();

    // Show what is in each direction so the player is not guessing into walls.
    std::cout << "\nWhich direction?\n";
    std::cout << "1. North - " << describeExit(dungeon, row - 1, col) << "\n";
    std::cout << "2. South - " << describeExit(dungeon, row + 1, col) << "\n";
    std::cout << "3. East  - " << describeExit(dungeon, row, col + 1) << "\n";
    std::cout << "4. West  - " << describeExit(dungeon, row, col - 1) << "\n";
    std::cout << "5. Stay here\n";

    int choice = Input::readInt("Choose a direction (1-5): ", 1, 5);

    if (choice == 5)
    {
        return;
    }

    int newRow = row;
    int newCol = col;

    if (choice == 1)
    {
        newRow--;
    }
    else if (choice == 2)
    {
        newRow++;
    }
    else if (choice == 3)
    {
        newCol++;
    }
    else
    {
        newCol--;
    }

    if (!dungeon.isInside(newRow, newCol))
    {
        std::cout << "\nYou reach the outer wall of the vault. There is nothing in that direction.\n";
        return;
    }

    if (dungeon.getRoom(newRow, newCol).isWall())
    {
        std::cout << "\nSolid rock blocks the way.\n";
        return;
    }

    // Remember where we came from in case the player runs from a fight.
    int previousRow = player.getRow();
    int previousCol = player.getCol();

    player.setPosition(newRow, newCol);
    player.countMove();

    Room& room = dungeon.getRoom(newRow, newCol);
    room.markVisited();
    describeRoom(room);

    if (room.hasLivingEnemy())
    {
        // getEnemy() returns a pointer; *enemy gives fight() the real Enemy object.
        Enemy* enemy = room.getEnemy();
        bool foughtToTheEnd = fight(player, *enemy);

        if (!foughtToTheEnd)
        {
            player.setPosition(previousRow, previousCol);
            std::cout << "You retreat to the " << dungeon.getRoom(previousRow, previousCol).getName() << ".\n";
        }
    }
}

std::string Game::describeExit(const Dungeon& dungeon, int row, int col) const
{
    // Check the edge of the map first. getRoom must not be called with a
    // position that is off the grid.
    if (!dungeon.isInside(row, col))
    {
        return "blocked (outer wall)";
    }

    const Room& room = dungeon.getRoom(row, col);

    if (room.isWall())
    {
        return "blocked (solid rock)";
    }

    // isKnown is true for rooms the player has visited and for rooms the
    // shrine has revealed.
    if (!room.isKnown())
    {
        return "unexplored";
    }

    if (room.hasLivingEnemy())
    {
        return room.getName() + " (enemy here)";
    }

    if (!room.isVisited())
    {
        return room.getName() + " (not visited yet)";
    }

    return room.getName();
}

void Game::pickUpItems(Player& player, Room& room)
{
    if (!room.hasItems())
    {
        std::cout << "\nThere is nothing here to pick up.\n";
        return;
    }

    // Grabbing things without looking around first sets off the room's trap.
    if (room.hasArmedTrap())
    {
        int trapDamage = room.getTrapDamage();
        player.takeDamage(trapDamage);
        room.disarmTrap();

        std::cout << "\nA trap goes off as you reach down: " << room.getTrapDescription() << "!\n";
        std::cout << "You take " << trapDamage << " damage. Health: "
                  << player.getHealth() << "/" << player.getMaxHealth() << "\n";
        std::cout << "(Look around before picking things up to spot traps.)\n";

        if (!player.isAlive())
        {
            // The items stay where they are. The play loop ends the run.
            return;
        }
    }

    std::vector<Item> found = room.takeItems();

    std::cout << "\n";
    for (const Item& item : found)
    {
        if (item.getType() == ItemType::Note)
        {
            // Pages go into the journal, not the inventory, so they do not
            // fill up the Use item list. The item value is the page number.
            player.getJournal().addPage(item.getValue());
            std::cout << "You picked up: " << item.getName() << ". It goes into your journal ("
                      << player.getJournal().getPagesFound() << " of "
                      << player.getJournal().getTotalPages() << " pages).\n";
        }
        else
        {
            player.addItem(item);
            std::cout << "You picked up: " << item.getDescription() << "\n";
        }
    }
}

bool Game::useItem(Player& player)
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

bool Game::fight(Player& player, Enemy& enemy)
{
    std::cout << "\n*** The " << enemy.getName() << " attacks! ***\n";

    while (player.isAlive() && enemy.isAlive())
    {
        std::cout << "\nYour health: " << player.getHealth() << "/" << player.getMaxHealth()
                  << "   " << enemy.getName() << " health: " << enemy.getHealth() << "\n";
        std::cout << "1. Attack\n";
        std::cout << "2. Use item\n";
        std::cout << "3. Run back the way you came\n";

        int choice = Input::readInt("Choose an action (1-3): ", 1, 3);

        if (choice == 3)
        {
            std::cout << "\nYou break away from the fight.\n";
            return false;
        }

        if (choice == 2)
        {
            bool drankPotion = useItem(player);

            if (!drankPotion)
            {
                // Nothing was used, so the turn is not spent. Show the menu again.
                continue;
            }

            // Drinking a potion takes the turn, so the enemy still attacks below.
        }
        else
        {
            int damageDealt = rollDamage(player.getAttackPower());
            enemy.takeDamage(damageDealt);
            std::cout << "\nYou hit the " << enemy.getName() << " for " << damageDealt << " damage.\n";

            if (!enemy.isAlive())
            {
                std::cout << "The " << enemy.getName() << " collapses. You won the fight!\n";
                break;
            }
        }

        int damageTaken = rollDamage(enemy.getAttackPower());
        player.takeDamage(damageTaken);
        std::cout << "The " << enemy.getName() << " hits you for " << damageTaken << " damage.\n";
    }

    return true;
}

int Game::rollDamage(int attackPower) const
{
    int damage = Random::range(attackPower - 1, attackPower + 1);

    // A very weak attacker could roll 0, and a hit should always do something.
    if (damage < 1)
    {
        damage = 1;
    }

    return damage;
}
