#include "Game.h"

#include "Input.h"
#include "Item.h"

#include <iostream>
#include <string>
#include <vector>

void Game::run()
{
    bool running = true;

    while (running)
    {
        showTitle();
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
    std::cout << "- Move north, south, east or west to explore. Solid rock blocks some paths.\n";
    std::cout << "- Some rooms are guarded. You can attack or run back the way you came.\n";
    std::cout << "- Pick up items you find. A weapon in your inventory raises your attack.\n";
    std::cout << "- Use View map to see where you have been.\n";
    std::cout << "- If your health reaches 0, the run is over.\n";

    Input::waitForEnter();
}

void Game::playGame()
{
    std::string name = Input::readLine("\nWhat is your name, explorer? ");

    Player player(name);
    Dungeon dungeon;

    player.setPosition(dungeon.getStartRow(), dungeon.getStartCol());

    Room& startRoom = dungeon.getRoom(player.getRow(), player.getCol());
    startRoom.markVisited();

    std::cout << "\nWelcome, " << player.getName() << ". The way out is gone. The only path is deeper.\n";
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
        std::cout << "4. View character\n";
        std::cout << "5. View map\n";
        std::cout << "6. Quit to main menu\n";

        int choice = Input::readInt("What will you do? (1-6): ", 1, 6);

        switch (choice)
        {
        case 1:
            movePlayer(player, dungeon);
            break;
        case 2:
            describeRoom(currentRoom);
            break;
        case 3:
            pickUpItems(player, currentRoom);
            break;
        case 4:
            player.printStatus();
            break;
        case 5:
            dungeon.printMap(player.getRow(), player.getCol());
            break;
        default:
            std::cout << "\nYou leave the vault behind... for now.\n";
            playing = false;
            break;
        }
    }

    if (!player.isAlive())
    {
        std::cout << "\nYou have fallen in the Sunken Vault. Game over.\n";
        Input::waitForEnter();
    }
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
}

void Game::movePlayer(Player& player, Dungeon& dungeon)
{
    std::cout << "\nWhich direction?\n";
    std::cout << "1. North\n";
    std::cout << "2. South\n";
    std::cout << "3. East\n";
    std::cout << "4. West\n";
    std::cout << "5. Stay here\n";

    int choice = Input::readInt("Choose a direction (1-5): ", 1, 5);

    if (choice == 5)
    {
        return;
    }

    int newRow = player.getRow();
    int newCol = player.getCol();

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

void Game::pickUpItems(Player& player, Room& room)
{
    if (!room.hasItems())
    {
        std::cout << "\nThere is nothing here to pick up.\n";
        return;
    }

    std::vector<Item> found = room.takeItems();

    std::cout << "\n";
    for (const Item& item : found)
    {
        player.addItem(item);
        std::cout << "You picked up: " << item.getDescription() << "\n";
    }
}

bool Game::fight(Player& player, Enemy& enemy)
{
    std::cout << "\n*** The " << enemy.getName() << " attacks! ***\n";

    while (player.isAlive() && enemy.isAlive())
    {
        std::cout << "\nYour health: " << player.getHealth() << "/" << player.getMaxHealth()
                  << "   " << enemy.getName() << " health: " << enemy.getHealth() << "\n";
        std::cout << "1. Attack\n";
        std::cout << "2. Run back the way you came\n";

        int choice = Input::readInt("Choose an action (1-2): ", 1, 2);

        if (choice == 2)
        {
            std::cout << "\nYou break away from the fight.\n";
            return false;
        }

        int damageDealt = player.getAttackPower();
        enemy.takeDamage(damageDealt);
        std::cout << "\nYou hit the " << enemy.getName() << " for " << damageDealt << " damage.\n";

        if (!enemy.isAlive())
        {
            std::cout << "The " << enemy.getName() << " collapses. You won the fight!\n";
            break;
        }

        int damageTaken = enemy.getAttackPower();
        player.takeDamage(damageTaken);
        std::cout << "The " << enemy.getName() << " hits you for " << damageTaken << " damage.\n";
    }

    return true;
}
