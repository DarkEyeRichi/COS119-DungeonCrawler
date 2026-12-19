#pragma once

#include "Difficulty.h"
#include "Enemy.h"
#include "Room.h"
#include "Trader.h"

#include <istream>
#include <memory>
#include <ostream>
#include <string>
#include <vector>

// The treasure that wins the game. The dungeon puts it in the last room and
// Game checks for it in the inventory. Both use this name, so they can never
// look for two different things.
const std::string CROWN_NAME = "Vault Crown";

// The whole map: a 2D grid of rooms plus every enemy that lives in it.
class Dungeon
{
public:
    // Builds the starting layout. The difficulty is used when the enemies
    // are created.
    Dungeon(const Difficulty& difficulty);

    int getRowCount() const;
    int getColCount() const;
    int getStartRow() const;
    int getStartCol() const;

    // True when the position is on the grid (it may still be solid rock).
    bool isInside(int row, int col) const;

    // Returns a reference so callers change the real room, not a copy.
    Room& getRoom(int row, int col);

    // Read-only version, used when the caller only needs to look at a room.
    const Room& getRoom(int row, int col) const;

    // The difficulty this dungeon was built with.
    const Difficulty& getDifficulty() const;

    // The smuggler's ghost and what it has for sale. There is one in the
    // dungeon, in the room that has the Trader feature.
    Trader& getTrader();

    // Numbers for the run summary. Solid rock cells are not counted as rooms.
    int countRooms() const;
    int countVisitedRooms() const;
    int countEnemies() const;
    int countDefeatedEnemies() const;

    // Marks every room as revealed so the whole map can be seen.
    void revealAll();

    // Draws the grid and marks where the player is standing.
    void printMap(int playerRow, int playerCol) const;

    // Writes every room, every enemy and the trader to the save file. The
    // layout is not written, because the dungeon is always built the same way.
    void save(std::ostream& out) const;

    // Reads back what save wrote. Returns false when the file is damaged.
    // After a false the dungeon is only half loaded and must not be used.
    bool load(std::istream& in);

private:
    void buildLayout();

    // Creates an Enemy, gives it to m_enemies to look after, and returns a
    // plain pointer to it so a room can be told which enemy stands in it.
    // The health and attack passed in are the normal numbers. The difficulty
    // is added to them here.
    Enemy* createEnemy(const std::string& name, int health, int attackPower, EnemyTrait trait);

    Difficulty m_difficulty;
    std::vector<std::vector<Room>> m_grid;

    // The dungeon owns every enemy. Each unique_ptr deletes its Enemy when
    // the dungeon is destroyed, so there is no destructor to write and no
    // delete to forget. A unique_ptr cannot be copied, so a Dungeon cannot
    // be copied either, and two dungeons can never own the same enemies.
    std::vector<std::unique_ptr<Enemy>> m_enemies;

    Trader m_trader;
    int m_startRow;
    int m_startCol;
};
