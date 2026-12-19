#pragma once

#include "Difficulty.h"
#include "Dungeon.h"
#include "Player.h"

#include <string>

// What has to be known before a saved run can be loaded. A Player cannot be
// created without a name and a background, and a Dungeon cannot be built
// without a difficulty, so these three are at the top of the file.
struct SaveHeader
{
    std::string playerName;
    Background background = Background::Diver;
    Difficulty difficulty{};
};

// One saved run, kept in a text file so it can be continued after the game
// has been closed. There is one file, so saving replaces the run that was
// saved before.
class SaveFile
{
public:
    SaveFile(const std::string& fileName);

    // True when there is a file to load. It can still turn out to be damaged.
    bool exists() const;

    // Reads only the top of the file. Returns false when there is no file
    // or the top of it is damaged.
    bool readHeader(SaveHeader& header) const;

    // Writes the whole run. Returns false when the file could not be written.
    bool save(const Player& player, const Dungeon& dungeon) const;

    // Fills in a Player and a Dungeon that were created from the header.
    // Returns false when the file is damaged. After a false both objects
    // are only half loaded and must not be used.
    bool load(Player& player, Dungeon& dungeon) const;

    // Deletes the file. Used when the saved run has ended.
    void erase() const;

private:
    std::string m_fileName;
};
