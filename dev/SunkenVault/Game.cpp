#include "Game.h"

#include "Combat.h"
#include "Input.h"
#include "InventoryMenu.h"
#include "Item.h"
#include "TradeMenu.h"

#include <iostream>
#include <string>
#include <vector>

// The longest name the player can type. It keeps the menus and the run
// summary on one line.
const std::size_t MAX_NAME_LENGTH = 20;

// A win in fewer moves than the limit earns a bonus for every move saved.
// How much each saved move is worth depends on the difficulty.
const int BONUS_MOVE_LIMIT = 25;

// Where the score board is kept. There is no folder in the name, so the file
// is created in the folder the game is started from.
const std::string SCORE_FILE_NAME = "sunken_vault_scores.txt";

// Where a saved run is kept. It goes in the same folder as the scores.
const std::string SAVE_FILE_NAME = "sunken_vault_save.txt";

Game::Game()
    : m_scores(SCORE_FILE_NAME), m_saveFile(SAVE_FILE_NAME)
{
}

void Game::run()
{
    bool running = true;

    while (running)
    {
        showTitle();
        showMainMenu();

        int choice = Input::readChoice("Choose an option", 1, 5);

        if (choice == 1)
        {
            startNewGame();
        }
        else if (choice == 2)
        {
            continueGame();
        }
        else if (choice == 3)
        {
            showHowToPlay();
        }
        else if (choice == 4)
        {
            m_scores.print();
            Input::waitForEnter();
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

void Game::showMainMenu() const
{
    if (!m_scores.isEmpty())
    {
        std::cout << "Score to beat: " << m_scores.getBest().score << " gold by "
                  << m_scores.getBest().playerName << "\n";
    }

    std::cout << "1. New Game\n";
    std::cout << "2. Continue - " << describeSavedRun() << "\n";
    std::cout << "3. How to Play\n";
    std::cout << "4. Top scores\n";
    std::cout << "5. Quit\n";
}

std::string Game::describeSavedRun() const
{
    if (!m_saveFile.exists())
    {
        return "no saved run yet";
    }

    SaveHeader header;

    if (!m_saveFile.readHeader(header))
    {
        return "the save file is damaged";
    }

    return header.playerName + " the " + getBackgroundName(header.background)
        + ", " + header.difficulty.name;
}

void Game::showHowToPlay() const
{
    // The instructions are split over two screens so the first lines do not
    // scroll off the top of the console before they can be read.
    std::cout << "\n--- How to Play (1 of 2): Exploring ---\n";
    std::cout << "You are exploring a flooded vault one room at a time.\n";
    std::cout << "- Every choice is made by typing the number next to it and pressing Enter.\n";
    std::cout << "- A new game starts by picking a background. Each one changes how you start.\n";
    std::cout << "- Then you pick a difficulty. Low Tide makes every enemy weaker and High Tide\n";
    std::cout << "  makes every enemy stronger. A harder run pays a bigger speed bonus.\n";
    std::cout << "- Move north, south, east or west to explore. Solid rock blocks some paths.\n";
    std::cout << "- The Move menu shows what lies in each direction before you choose.\n";
    std::cout << "- Pick up items you find. A weapon in your inventory raises your attack.\n";
    std::cout << "- Look around searches the room. It can find hidden treasure, and it spots\n";
    std::cout << "  traps before they go off. Grabbing items without looking first is a risk.\n";
    std::cout << "- Use View map to see where you have been.\n";
    std::cout << "- Some rooms add an extra choice to the menu. The Quiet Shrine grants one\n";
    std::cout << "  blessing per run: full health, +1 attack, or the whole map.\n";
    std::cout << "- A ghost in the Smuggler's Cache trades potions and a better weapon for\n";
    std::cout << "  treasure. Treasure you trade away is not counted in your score.\n";
    std::cout << "- Journal pages are scattered around the vault. Read journal shows the ones\n";
    std::cout << "  you have found. Together they tell how the vault flooded.\n";

    Input::waitForEnter();

    std::cout << "\n--- How to Play (2 of 2): Fighting, winning and saving ---\n";
    std::cout << "- Some rooms are guarded. You can attack or run back the way you came.\n";
    std::cout << "- Every hit does a little more or less damage, so no two fights go the same way.\n";
    std::cout << "- Any attack can miss, and a critical hit does double damage. That goes for\n";
    std::cout << "  you and for the enemy.\n";
    std::cout << "- Each kind of enemy fights differently. One is hard to hit, one wears armor,\n";
    std::cout << "  one heals itself and one hits harder when it is hurt. The fight tells you which.\n";
    std::cout << "- A beaten enemy can leave something behind. Some drops are certain and some\n";
    std::cout << "  are down to luck. Use Pick up items to take them.\n";
    std::cout << "- Use item lets you drink a potion to recover health, even during a fight.\n";
    std::cout << "- If your health reaches 0, the run is over.\n";
    std::cout << "- Find the " << CROWN_NAME << " at the bottom of the vault to win. A run can end in\n";
    std::cout << "  more than one way. Finding every journal page gives you a choice at the end.\n";
    std::cout << "- Treasure you are carrying when the run ends is added up as your score.\n";
    std::cout << "- Winning in fewer than 25 moves adds a speed bonus. The end of a run also\n";
    std::cout << "  shows a summary. The five best runs are kept under Top scores on the main\n";
    std::cout << "  menu, and they are still there the next time you play.\n";
    std::cout << "- Quit to main menu lets you save the run first. Continue on the main menu\n";
    std::cout << "  picks it up again, even after the game has been closed. There is one save,\n";
    std::cout << "  and it is removed when that run ends.\n";

    Input::waitForEnter();
}

void Game::startNewGame()
{
    std::string name = Input::readLine("\nWhat is your name, explorer? ", MAX_NAME_LENGTH);
    Background background = chooseBackground();
    Difficulty difficulty = chooseDifficulty();

    Player player(name, background);
    Dungeon dungeon(difficulty);

    player.setPosition(dungeon.getStartRow(), dungeon.getStartCol());

    Room& startRoom = dungeon.getRoom(player.getRow(), player.getCol());
    startRoom.markVisited();

    std::cout << "\nWelcome, " << player.getName() << " the " << player.getBackgroundName()
              << ". The way out is gone. The only path is deeper.\n";
    describeRoom(startRoom);

    playRun(player, dungeon, false);
}

void Game::continueGame()
{
    if (!m_saveFile.exists())
    {
        std::cout << "\nThere is no saved run yet. Start a New Game, then choose Quit to main menu\n";
        std::cout << "and Save and quit. After that the run can be continued from here.\n";
        Input::waitForEnter();
        return;
    }

    SaveHeader header;

    if (!m_saveFile.readHeader(header))
    {
        showDamagedSave();
        return;
    }

    // The header has what the two constructors need. The rest of the file
    // then fills in everything that changed during the run.
    Player player(header.playerName, header.background);
    Dungeon dungeon(header.difficulty);

    if (!m_saveFile.load(player, dungeon))
    {
        // player and dungeon are only half loaded here. They are local to
        // this function, so returning throws both of them away.
        showDamagedSave();
        return;
    }

    std::cout << "\nWelcome back, " << player.getName() << " the " << player.getBackgroundName()
              << ". The water has not gone down.\n";
    describeRoom(dungeon.getRoom(player.getRow(), player.getCol()));

    playRun(player, dungeon, true);
}

void Game::showDamagedSave() const
{
    std::cout << "\nThe save file (" << SAVE_FILE_NAME << ") is damaged and cannot be loaded.\n";
    std::cout << "Nothing was changed. Saving a new run will replace the file.\n";
    Input::waitForEnter();
}

void Game::playRun(Player& player, Dungeon& dungeon, bool fromSave)
{
    bool playing = true;

    while (playing)
    {
        // A reference, so changes (like picking up items) affect the real room.
        Room& currentRoom = dungeon.getRoom(player.getRow(), player.getCol());

        int choice = chooseGameAction(player, currentRoom);
        playing = doGameAction(choice, player, dungeon, currentRoom);

        // The run also ends as soon as the crown is in the inventory, or
        // when the player's health runs out.
        bool won = player.hasItem(CROWN_NAME);

        if (won || !player.isAlive())
        {
            Ending ending = Ending::Fallen;

            if (won)
            {
                // A player who knows the whole story decides here what
                // happens to the crown.
                ending = EndingScene::chooseWinEnding(player);
            }

            finishRun(player, dungeon, ending);

            if (fromSave)
            {
                // A finished run cannot be continued. Without this the same
                // save could be loaded and won again and again.
                m_saveFile.erase();
                std::cout << "This run is over, so its save has been removed.\n";
            }

            Input::waitForEnter();
            playing = false;
        }
    }
}

int Game::chooseGameAction(const Player& player, const Room& room) const
{
    std::cout << "\n=== " << room.getName() << " ===   Health: "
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
    std::string roomAction = getRoomActionLabel(room);
    int lastChoice = 7;

    if (!roomAction.empty())
    {
        std::cout << "8. " << roomAction << "\n";
        lastChoice = 8;
    }

    std::cout << "0. Quit to main menu\n";

    return Input::readChoice("What will you do?", 0, lastChoice);
}

bool Game::doGameAction(int choice, Player& player, Dungeon& dungeon, Room& room)
{
    switch (choice)
    {
    case 0:
        if (leaveRun(player, dungeon))
        {
            std::cout << "\nYou leave the vault behind... for now.\n";
            return false;
        }
        break;
    case 1:
        movePlayer(player, dungeon);
        break;
    case 2:
        lookAround(room);
        break;
    case 3:
        pickUpItems(player, room);
        break;
    case 4:
        InventoryMenu::useItem(player);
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
        // The menu only allows 8 when the room has an action to offer.
        useRoomAction(player, dungeon, room);
        break;
    }

    return true;
}

Background Game::chooseBackground() const
{
    // Each line says what the choice changes, so the player is not guessing.
    std::cout << "\nWho were you before you came down here?\n";
    std::cout << "1. Diver    - tougher: 36 health instead of 30\n";
    std::cout << "2. Guard    - stronger: attack 5 instead of 4\n";
    std::cout << "3. Smuggler - prepared: starts with a Small Potion and pays less when trading\n";

    int choice = Input::readChoice("Choose a background", 1, 3);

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

Difficulty Game::chooseDifficulty() const
{
    std::vector<Difficulty> levels = DifficultyList::getAll();

    std::cout << "\nHow high is the water tonight?\n";

    // The menu is printed from the list, so the numbers on screen are
    // always the numbers the game uses.
    for (std::size_t i = 0; i < levels.size(); i++)
    {
        std::cout << (i + 1) << ". " << levels[i].name << " - " << levels[i].description
                  << ", speed bonus " << levels[i].bonusPerMove << "\n";
    }

    std::cout << "The speed bonus is the gold a win pays for every move under "
              << BONUS_MOVE_LIMIT << ".\n";

    int choice = Input::readChoice("Choose a difficulty", 1, static_cast<int>(levels.size()));

    // The choices start at 1 and the vector starts at 0.
    return levels[choice - 1];
}

void Game::finishRun(const Player& player, const Dungeon& dungeon, Ending ending)
{
    // Every ending except falling in the vault is a win.
    bool won = (ending != Ending::Fallen);

    EndingScene::show(ending, player);

    // The dungeon remembers the difficulty it was built with.
    int bonusPerMove = dungeon.getDifficulty().bonusPerMove;
    int speedBonus = getSpeedBonus(player, bonusPerMove, won);

    showScore(player, speedBonus, bonusPerMove, won);
    showRunSummary(player, dungeon, ending);
    recordScore(player, dungeon, player.getTreasureValue() + speedBonus, won);
}

int Game::getSpeedBonus(const Player& player, int bonusPerMove, bool won) const
{
    // Only a win earns the bonus. A defeat keeps the treasure score and nothing more.
    if (!won || player.getMoveCount() >= BONUS_MOVE_LIMIT)
    {
        return 0;
    }

    return (BONUS_MOVE_LIMIT - player.getMoveCount()) * bonusPerMove;
}

void Game::showScore(const Player& player, int speedBonus, int bonusPerMove, bool won) const
{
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

    std::cout << "Treasure: " << treasure << " gold\n";

    if (won)
    {
        std::cout << "Speed bonus: " << speedBonus << " gold (" << bonusPerMove
                  << " for every move under " << BONUS_MOVE_LIMIT << ")\n";
    }

    std::cout << "Total: " << (treasure + speedBonus) << " gold\n";
}

void Game::showRunSummary(const Player& player, const Dungeon& dungeon, Ending ending) const
{
    std::cout << "\n--- Run summary ---\n";
    std::cout << "Ending: " << EndingScene::getTitle(ending) << "\n";
    std::cout << "Background: " << player.getBackgroundName() << "\n";
    std::cout << "Difficulty: " << dungeon.getDifficulty().name << "\n";
    std::cout << "Rooms explored: " << dungeon.countVisitedRooms() << " of " << dungeon.countRooms() << "\n";
    std::cout << "Enemies beaten: " << dungeon.countDefeatedEnemies() << " of " << dungeon.countEnemies() << "\n";
    std::cout << "Moves taken: " << player.getMoveCount() << "\n";
    std::cout << "Journal pages found: " << player.getJournal().getPagesFound() << " of "
              << player.getJournal().getTotalPages() << "\n";
}

void Game::recordScore(const Player& player, const Dungeon& dungeon, int score, bool won)
{
    std::cout << "\n";

    if (score == 0)
    {
        std::cout << "A run needs some treasure to get on the score board.\n";
        return;
    }

    ScoreEntry entry;
    entry.score = score;
    entry.won = won;
    entry.background = player.getBackgroundName();
    entry.difficulty = dungeon.getDifficulty().name;
    entry.playerName = player.getName();

    int place = m_scores.add(entry);

    if (place == 0)
    {
        std::cout << "This run did not make the top scores. The best is "
                  << m_scores.getBest().score << " gold.\n";
        return;
    }

    if (place == 1)
    {
        std::cout << "New best score!\n";
    }
    else
    {
        std::cout << "This run is number " << place << " on the score board. The best is "
                  << m_scores.getBest().score << " gold.\n";
    }

    // The board in memory is already updated, so the game carries on with it
    // even if the file could not be written.
    if (!m_scores.save())
    {
        std::cout << "The score board could not be saved to " << SCORE_FILE_NAME
                  << ". It will be lost when the game closes.\n";
    }
}

bool Game::leaveRun(const Player& player, const Dungeon& dungeon)
{
    // Asking first means one wrong key at the game menu cannot end a run.
    std::cout << "\nLeave the vault?\n";
    std::cout << "1. Save and quit       - come back to this run with Continue on the main menu.\n";
    std::cout << "                         There is one save, so this replaces any run saved before.\n";
    std::cout << "2. Quit without saving - everything since your last save is lost\n";
    std::cout << "3. Keep playing\n";

    int choice = Input::readChoice("Choose an option", 1, 3);

    if (choice == 3)
    {
        return false;
    }

    if (choice == 1)
    {
        if (!m_saveFile.save(player, dungeon))
        {
            // Leaving now would lose the run, so the player stays in it.
            std::cout << "\nThe run could not be saved to " << SAVE_FILE_NAME
                      << ". You are still in the vault.\n";
            return false;
        }

        std::cout << "\nRun saved to " << SAVE_FILE_NAME << ".\n";
    }

    return true;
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

    describeFeature(room);
}

void Game::describeFeature(const Room& room) const
{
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
        Trader& trader = dungeon.getTrader();
        TradeMenu::run(player, trader);

        // Once everything is sold the room stops offering the trade.
        if (!trader.hasOffers())
        {
            room.markFeatureUsed();
        }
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

    int choice = Input::readChoice("Choose a blessing", 1, 4);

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

    int choice = chooseDirection(dungeon, row, col);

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

    enterRoom(player, dungeon, newRow, newCol);
}

int Game::chooseDirection(const Dungeon& dungeon, int row, int col) const
{
    // Show what is in each direction so the player is not guessing into walls.
    std::cout << "\nWhich direction?\n";
    std::cout << "1. North - " << describeExit(dungeon, row - 1, col) << "\n";
    std::cout << "2. South - " << describeExit(dungeon, row + 1, col) << "\n";
    std::cout << "3. East  - " << describeExit(dungeon, row, col + 1) << "\n";
    std::cout << "4. West  - " << describeExit(dungeon, row, col - 1) << "\n";
    std::cout << "5. Stay here\n";

    return Input::readChoice("Choose a direction", 1, 5);
}

void Game::enterRoom(Player& player, Dungeon& dungeon, int row, int col)
{
    // Remember where the player came from in case they run from a fight.
    int previousRow = player.getRow();
    int previousCol = player.getCol();

    player.setPosition(row, col);
    player.countMove();

    Room& room = dungeon.getRoom(row, col);
    room.markVisited();
    describeRoom(room);

    if (!room.hasLivingEnemy())
    {
        return;
    }

    // getEnemy() returns a pointer; *enemy gives Combat the real Enemy object.
    Enemy* enemy = room.getEnemy();
    Combat combat(player, *enemy);
    FightResult result = combat.run();

    if (result == FightResult::PlayerRan)
    {
        player.setPosition(previousRow, previousCol);
        std::cout << "You retreat to the " << dungeon.getRoom(previousRow, previousCol).getName() << ".\n";
    }
    else if (result == FightResult::PlayerWon)
    {
        dropLoot(*enemy, room);
    }
}

void Game::dropLoot(Enemy& enemy, Room& room)
{
    std::vector<Item> drops = enemy.rollDrops();

    if (drops.empty())
    {
        return;
    }

    std::cout << "\nThe " << enemy.getName() << " leaves something behind:\n";

    for (const Item& item : drops)
    {
        // The drop lands on the floor, so Pick up items works on it the
        // same way it does for anything else in the room.
        room.addItem(item);
        std::cout << "  - " << item.getDescription() << "\n";
    }

    std::cout << "Use Pick up items to take it.\n";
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

void Game::triggerTrap(Player& player, Room& room)
{
    int trapDamage = room.getTrapDamage();
    player.takeDamage(trapDamage);
    room.disarmTrap();

    std::cout << "\nA trap goes off as you reach down: " << room.getTrapDescription() << "!\n";
    std::cout << "You take " << trapDamage << " damage. Health: "
              << player.getHealth() << "/" << player.getMaxHealth() << "\n";
    std::cout << "(Look around before picking things up to spot traps.)\n";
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
        triggerTrap(player, room);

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
