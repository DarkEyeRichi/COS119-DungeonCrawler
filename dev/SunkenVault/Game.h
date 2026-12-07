#pragma once

#include "Dungeon.h"
#include "Enemy.h"
#include "Player.h"
#include "Room.h"
#include "Trader.h"

#include <string>

// Runs the menus and connects the Player, Dungeon, Rooms and Enemies.
class Game
{
public:
    // Shows the main menu until the user chooses to quit.
    void run();

private:
    void showTitle() const;
    void showHowToPlay() const;

    // One full play session, from naming the character to quitting or dying.
    void playGame();

    // Shows the three backgrounds with what each one changes and returns
    // the one the player picks.
    Background chooseBackground() const;

    // Asks the player to confirm before a run is abandoned.
    // Returns true only when they choose to quit.
    bool confirmQuit() const;

    // Lists the treasure the player ended the run with, adds the speed bonus
    // for a win, and prints the run summary. Shown after a win and after a
    // defeat. Returns the final score.
    int showScore(const Player& player, const Dungeon& dungeon, bool won) const;

    // Compares a finished run with the best one so far and remembers the higher score.
    void recordScore(int score);

    // Prints the room text, any enemy standing in it, and items on the floor.
    void describeRoom(const Room& room) const;

    // Describes the room and then searches it. A search makes any trap safe
    // and moves hidden items onto the floor where they can be picked up.
    void lookAround(Room& room);

    // The text for the extra menu choice a room offers, for example
    // "Pray at the shrine". Empty when the room has nothing to offer.
    std::string getRoomActionLabel(const Room& room) const;

    // Runs the room's extra action when the player picks it from the menu.
    void useRoomAction(Player& player, Dungeon& dungeon, Room& room);

    // Lets the player pick one blessing: full health, more attack, or the
    // whole map. The shrine only answers once in a run.
    void prayAtShrine(Player& player, Dungeon& dungeon, Room& room);

    // Lets the player swap treasure for the ghost's goods. One treasure pays
    // for one item and no change is given.
    void tradeWithGhost(Player& player, Trader& trader, Room& room);

    // What the ghost asks this player for an offer. Smugglers pay less.
    int getTradePrice(const Player& player, int basePrice) const;

    // Asks for a direction, checks it is allowed, and moves the player.
    void movePlayer(Player& player, Dungeon& dungeon);

    // Text shown next to a direction in the Move menu: the room name if the
    // player has been there, "unexplored" if not, or why the way is blocked.
    std::string describeExit(const Dungeon& dungeon, int row, int col) const;

    // Moves every item from the room floor into the player's inventory.
    void pickUpItems(Player& player, Room& room);

    // Lets the player choose an item from the inventory.
    // Returns true only when a potion was actually drunk.
    bool useItem(Player& player);

    // Turn-based fight. Returns false if the player ran away,
    // true if the fight ended with someone defeated.
    bool fight(Player& player, Enemy& enemy);

    // Works out the damage for one hit: the attack power give or take 1,
    // and never less than 1.
    int rollDamage(int attackPower) const;

    // The best score since the program started. A Game object lives for the
    // whole session, so this is kept from one run to the next. It is lost
    // when the program closes because there is no save file yet.
    int m_bestScore = 0;
    bool m_hasBestScore = false;
};
