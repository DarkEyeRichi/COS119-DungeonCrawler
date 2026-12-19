#pragma once

#include "Difficulty.h"
#include "Dungeon.h"
#include "Ending.h"
#include "Enemy.h"
#include "Player.h"
#include "Room.h"
#include "SaveFile.h"
#include "ScoreBoard.h"

#include <string>

// Runs the main menu and one run of the dungeon, and connects the Player,
// the Dungeon and the Rooms. Fights are handed to the Combat class, the
// Use item menu to InventoryMenu, trading to TradeMenu and the save file
// to SaveFile.
class Game
{
public:
    // Loads the scores from earlier sessions.
    Game();

    // Shows the main menu until the user chooses to quit.
    void run();

private:
    // --- Main menu ---
    void showTitle() const;

    // Prints the score to beat and the five choices.
    void showMainMenu() const;

    // The text next to Continue on the main menu: whose run is saved, or
    // that there is nothing to continue.
    std::string describeSavedRun() const;

    void showHowToPlay() const;

    // --- One run ---

    // Asks for a name, a background and a difficulty, then starts a run.
    void startNewGame();

    // Loads the saved run and carries on with it. Says why when it cannot.
    void continueGame();

    // Tells the player the save file cannot be used.
    void showDamagedSave() const;

    // The game menu, repeated until the run is won, lost or left.
    // fromSave is true when the run was loaded from the save file.
    void playRun(Player& player, Dungeon& dungeon, bool fromSave);

    // Shows the three backgrounds with what each one changes and returns
    // the one the player picks.
    Background chooseBackground() const;

    // Shows the difficulty settings with what each one changes and returns
    // the one the player picks.
    Difficulty chooseDifficulty() const;

    // Prints the game menu for this room and returns the player's choice.
    int chooseGameAction(const Player& player, const Room& room) const;

    // Carries out one choice from the game menu.
    // Returns false when the player quits the run.
    bool doGameAction(int choice, Player& player, Dungeon& dungeon, Room& room);

    // Asks how the player wants to leave: save first, leave without saving,
    // or stay. Returns true when the run should end. A save that fails
    // keeps the player in the run so nothing is lost.
    bool leaveRun(const Player& player, const Dungeon& dungeon);

    // --- End of a run ---

    // Shows the last scene, the score and the run summary, and updates the
    // score board. Used after a win and after a defeat.
    void finishRun(const Player& player, const Dungeon& dungeon, Ending ending);

    // The bonus for winning in few moves. It is 0 after a defeat.
    // bonusPerMove comes from the difficulty of the run.
    int getSpeedBonus(const Player& player, int bonusPerMove, bool won) const;

    // Lists the treasure the player ended the run with and the total score.
    void showScore(const Player& player, int speedBonus, int bonusPerMove, bool won) const;

    // The ending, the background and difficulty, rooms explored, enemies
    // beaten, moves taken and journal pages found.
    void showRunSummary(const Player& player, const Dungeon& dungeon, Ending ending) const;

    // Puts a finished run on the score board if it is good enough, saves the
    // board and tells the player what place it got.
    void recordScore(const Player& player, const Dungeon& dungeon, int score, bool won);

    // --- Rooms ---

    // Prints the room text, any enemy standing in it, and items on the floor.
    void describeRoom(const Room& room) const;

    // Adds a line about the shrine or the trader when the room has one.
    void describeFeature(const Room& room) const;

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

    // --- Moving ---

    // Asks for a direction, checks it is allowed, and moves the player.
    void movePlayer(Player& player, Dungeon& dungeon);

    // Prints the Move menu for the room at this position and returns the choice.
    int chooseDirection(const Dungeon& dungeon, int row, int col) const;

    // Text shown next to a direction in the Move menu: the room name if the
    // player has been there, "unexplored" if not, or why the way is blocked.
    std::string describeExit(const Dungeon& dungeon, int row, int col) const;

    // Puts the player in the room at this position and describes it. An
    // enemy in the room starts a fight. Running from it sends the player
    // back to the room they came from.
    void enterRoom(Player& player, Dungeon& dungeon, int row, int col);

    // Puts whatever a beaten enemy dropped onto the floor of its room.
    void dropLoot(Enemy& enemy, Room& room);

    // --- Items ---

    // Moves every item from the room floor into the player's inventory.
    // An armed trap goes off first.
    void pickUpItems(Player& player, Room& room);

    // Sets off the room's trap, hurts the player and leaves the trap safe.
    void triggerTrap(Player& player, Room& room);

    // The best runs, from this session and from earlier ones.
    ScoreBoard m_scores;

    // The one run that can be saved and continued later.
    SaveFile m_saveFile;
};
