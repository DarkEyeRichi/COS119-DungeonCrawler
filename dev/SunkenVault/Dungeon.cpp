#include "Dungeon.h"

#include "Item.h"

#include <iostream>

Dungeon::Dungeon(const Difficulty& difficulty)
    : m_difficulty(difficulty), m_startRow(0), m_startCol(0)
{
    buildLayout();
}

int Dungeon::getRowCount() const
{
    return static_cast<int>(m_grid.size());
}

int Dungeon::getColCount() const
{
    if (m_grid.empty())
    {
        return 0;
    }

    return static_cast<int>(m_grid[0].size());
}

int Dungeon::getStartRow() const
{
    return m_startRow;
}

int Dungeon::getStartCol() const
{
    return m_startCol;
}

bool Dungeon::isInside(int row, int col) const
{
    return row >= 0 && row < getRowCount() && col >= 0 && col < getColCount();
}

Room& Dungeon::getRoom(int row, int col)
{
    return m_grid[row][col];
}

const Room& Dungeon::getRoom(int row, int col) const
{
    return m_grid[row][col];
}

Enemy* Dungeon::createEnemy(const std::string& name, int health, int attackPower, EnemyTrait trait)
{
    // Every enemy goes through this function, so the difficulty only has
    // to be applied here. On the normal setting both changes are 0.
    health += m_difficulty.enemyHealthChange;
    attackPower += m_difficulty.enemyAttackChange;

    // An easier setting must never leave an enemy with nothing.
    if (health < 1)
    {
        health = 1;
    }

    if (attackPower < 1)
    {
        attackPower = 1;
    }

    // make_unique creates the Enemy and puts it in a unique_ptr in one step.
    m_enemies.push_back(std::make_unique<Enemy>(name, health, attackPower, trait));

    // get() hands out a plain pointer to the same Enemy. The unique_ptr in
    // the vector is still the owner.
    return m_enemies.back().get();
}

void Dungeon::buildLayout()
{
    const int rowCount = 4;
    const int colCount = 4;

    // Start with a grid where every cell is solid rock,
    // then carve out the rooms the player can walk through.
    m_grid = std::vector<std::vector<Room>>(rowCount, std::vector<Room>(colCount));

    // Row 0
    m_grid[0][0] = Room("Entry Hall", "Cold water drips from the ceiling. The stairs behind you have collapsed.");
    m_grid[0][1] = Room("Dripping Corridor", "A narrow passage. Something skitters in the dark to the south.");
    m_grid[0][3] = Room("Flooded Cell", "Ankle-deep water covers the floor of an old prison cell. Something pale moves under it.");

    // Row 1
    m_grid[1][0] = Room("Old Armory", "Empty weapon racks line the walls. Most of the steel rusted away long ago.");
    m_grid[1][1] = Room("Guard Post", "An overturned table and a cold brazier. This was a checkpoint once.");
    m_grid[1][2] = Room("Collapsed Gallery", "Broken pillars lean against each other. You squeeze between them.");
    m_grid[1][3] = Room("Lantern Room", "A single lantern still burns here with a pale green flame.");

    // Row 2
    // [2][3] is left as solid rock on purpose. It sits right above The Sunken
    // Vault, so a room there would let the player walk in from the north and
    // skip the Vault Warden. The only way in is through the Tide Gate.
    m_grid[2][1] = Room("Bone Pit", "The floor is littered with bones. The air smells of salt and rot.");
    m_grid[2][2] = Room("Quiet Shrine", "A cracked stone altar stands under a carving of a closed eye.");

    // Row 3
    m_grid[3][0] = Room("Smuggler's Cache", "Rotten crates are stacked in a dead-end alcove.");
    m_grid[3][1] = Room("Lower Stair", "Worn steps lead down to the deepest level of the vault.");
    m_grid[3][2] = Room("Tide Gate", "A huge iron gate hangs half open. Seawater pulses through the bars.");
    m_grid[3][3] = Room("The Sunken Vault", "Gold glints under black water. You have found the heart of the vault.");

    // Items waiting on the floor
    m_grid[1][0].addItem(Item("Rusty Sword", ItemType::Weapon, 3));
    m_grid[0][3].addItem(Item("Small Potion", ItemType::Potion, 10));
    m_grid[2][2].addItem(Item("Small Potion", ItemType::Potion, 10));
    m_grid[3][0].addItem(Item("Silver Coins", ItemType::Treasure, 25));
    m_grid[3][3].addItem(Item(CROWN_NAME, ItemType::Treasure, 200));

    // Journal pages. The item value is the page number.
    m_grid[0][1].addItem(Item("Journal Page 1", ItemType::Note, 1));
    m_grid[1][3].addItem(Item("Journal Page 2", ItemType::Note, 2));
    m_grid[3][1].addItem(Item("Journal Page 3", ItemType::Note, 3));
    m_grid[2][2].addItem(Item("Journal Page 4", ItemType::Note, 4));

    // Hidden stashes. These only turn up when the player uses Look around.
    // None of them are needed to win, they are extra treasure for the score.
    m_grid[0][3].addHiddenItem(Item("Pearl Necklace", ItemType::Treasure, 30));
    m_grid[1][2].addHiddenItem(Item("Gold Ring", ItemType::Treasure, 15));
    m_grid[2][1].addHiddenItem(Item("Jade Idol", ItemType::Treasure, 40));

    // Traps. Each one guards the items in its room and goes off if the
    // player picks them up without looking around first.
    m_grid[1][0].setTrap("a weapon rack rigged to tip over when the sword is lifted", 3);
    m_grid[3][0].setTrap("a tripwire between the crates, tied to a dart launcher", 6);

    // Rooms with something extra to do in them
    m_grid[2][2].setFeature(RoomFeature::Shrine);
    m_grid[3][0].setFeature(RoomFeature::Trader);

    // What the smuggler's ghost sells. The number after each item is the
    // least a treasure has to be worth to pay for it.
    m_trader.addOffer(Item("Small Potion", ItemType::Potion, 10), 15);
    m_trader.addOffer(Item("Strong Potion", ItemType::Potion, 20), 25);
    m_trader.addOffer(Item("Smuggler's Cutlass", ItemType::Weapon, 5), 40);

    // Enemies guarding rooms. Each one has a different trait, so each fight
    // needs a different plan. The numbers are health and attack power.
    //
    // createEnemy returns a plain pointer, so -> is used to call addDrop on the
    // enemy it points to. The number after each drop is its chance out of 100.
    Enemy* rat = createEnemy("Vault Rat", 8, 2, EnemyTrait::Quick);
    rat->addDrop(Item("Tarnished Coin", ItemType::Treasure, 5), 50);
    m_grid[1][1].setEnemy(rat);

    Enemy* guard = createEnemy("Drowned Guard", 14, 4, EnemyTrait::Armored);
    guard->addDrop(Item("Small Potion", ItemType::Potion, 10), 100);
    guard->addDrop(Item("Guard's Signet", ItemType::Treasure, 20), 50);
    m_grid[2][1].setEnemy(guard);

    Enemy* leech = createEnemy("Bloated Leech", 10, 3, EnemyTrait::Draining);
    leech->addDrop(Item("Strong Potion", ItemType::Potion, 20), 100);
    m_grid[0][3].setEnemy(leech);

    Enemy* warden = createEnemy("Vault Warden", 22, 5, EnemyTrait::Enraged);
    warden->addDrop(Item("Warden's Seal", ItemType::Treasure, 30), 100);
    m_grid[3][2].setEnemy(warden);

    m_startRow = 0;
    m_startCol = 0;
}

const Difficulty& Dungeon::getDifficulty() const
{
    return m_difficulty;
}

Trader& Dungeon::getTrader()
{
    return m_trader;
}

int Dungeon::countRooms() const
{
    int count = 0;

    for (const std::vector<Room>& row : m_grid)
    {
        for (const Room& room : row)
        {
            if (!room.isWall())
            {
                ++count;
            }
        }
    }

    return count;
}

int Dungeon::countVisitedRooms() const
{
    int count = 0;

    for (const std::vector<Room>& row : m_grid)
    {
        for (const Room& room : row)
        {
            // Rooms the shrine revealed do not count. The player has to walk in.
            if (!room.isWall() && room.isVisited())
            {
                ++count;
            }
        }
    }

    return count;
}

int Dungeon::countEnemies() const
{
    return static_cast<int>(m_enemies.size());
}

int Dungeon::countDefeatedEnemies() const
{
    int count = 0;

    for (const std::unique_ptr<Enemy>& enemy : m_enemies)
    {
        if (!enemy->isAlive())
        {
            ++count;
        }
    }

    return count;
}

void Dungeon::revealAll()
{
    // References, so the real rooms in the grid are changed and not copies.
    for (std::vector<Room>& row : m_grid)
    {
        for (Room& room : row)
        {
            room.reveal();
        }
    }
}

void Dungeon::printMap(int playerRow, int playerCol) const
{
    std::cout << "\n      ";
    for (int col = 0; col < getColCount(); ++col)
    {
        std::cout << col << "   ";
    }
    std::cout << "\n";

    for (int row = 0; row < getRowCount(); ++row)
    {
        std::cout << "    +";
        for (int col = 0; col < getColCount(); ++col)
        {
            std::cout << "---+";
        }
        std::cout << "\n";

        std::cout << "  " << row << " |";
        for (int col = 0; col < getColCount(); ++col)
        {
            const Room& room = m_grid[row][col];
            char symbol = '?';

            if (row == playerRow && col == playerCol)
            {
                symbol = '@';
            }
            else if (room.isWall())
            {
                symbol = '#';
            }
            else if (room.isKnown() && room.hasLivingEnemy())
            {
                symbol = 'E';
            }
            else if (room.isVisited())
            {
                symbol = '.';
            }
            else if (room.isKnown())
            {
                // Seen through the shrine's blessing but not walked into yet.
                symbol = '~';
            }

            std::cout << " " << symbol << " |";
        }
        std::cout << "\n";
    }

    std::cout << "    +";
    for (int col = 0; col < getColCount(); ++col)
    {
        std::cout << "---+";
    }
    std::cout << "\n";

    std::cout << "  @ = you   . = explored   ? = unexplored   E = enemy seen   # = solid rock\n";
    std::cout << "  ~ = revealed by the shrine but not visited yet\n";
    std::cout << "  North is up. Row 0 is the top of the map.\n";
}

void Dungeon::save(std::ostream& out) const
{
    // Solid rock never changes, so only the rooms are written.
    for (const std::vector<Room>& row : m_grid)
    {
        for (const Room& room : row)
        {
            if (!room.isWall())
            {
                room.save(out);
            }
        }
    }

    for (const std::unique_ptr<Enemy>& enemy : m_enemies)
    {
        enemy->save(out);
    }

    m_trader.save(out);
}

bool Dungeon::load(std::istream& in)
{
    // The loops go through the rooms and the enemies in the same order save
    // did, so each one reads the lines it wrote.
    for (std::vector<Room>& row : m_grid)
    {
        for (Room& room : row)
        {
            if (!room.isWall() && !room.load(in))
            {
                return false;
            }
        }
    }

    for (const std::unique_ptr<Enemy>& enemy : m_enemies)
    {
        if (!enemy->load(in))
        {
            return false;
        }
    }

    return m_trader.load(in);
}
