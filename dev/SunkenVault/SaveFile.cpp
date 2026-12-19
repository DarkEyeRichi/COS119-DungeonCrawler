#include "SaveFile.h"

#include "Room.h"
#include "SaveFormat.h"

#include <cstdio>
#include <fstream>
#include <string>

// The first and last lines of every save file. The number is the version
// of the format. If the format ever changes the number changes with it, and
// a file in the old format is turned away and not misread.
const std::string FILE_START = "Sunken Vault save 1";
const std::string FILE_END = "end of save";

// Reads the top of a save file that is already open.
static bool readHeaderLines(std::istream& in, SaveHeader& header)
{
    std::string start;
    std::string difficultyName;
    int backgroundNumber = 0;

    if (!SaveFormat::readText(in, "file", start) || start != FILE_START)
    {
        return false;
    }

    if (!SaveFormat::readText(in, "name", header.playerName) || header.playerName.empty())
    {
        return false;
    }

    // The background is saved as its number in the Background enum.
    // Smuggler is the last one, so its number is the highest allowed.
    int lastBackground = static_cast<int>(Background::Smuggler);

    if (!SaveFormat::readNumber(in, "background", 0, lastBackground, backgroundNumber))
    {
        return false;
    }

    header.background = static_cast<Background>(backgroundNumber);

    if (!SaveFormat::readText(in, "difficulty", difficultyName))
    {
        return false;
    }

    // The file only has the name of the difficulty. The numbers that go
    // with it come from the same list the New Game menu uses.
    for (const Difficulty& level : DifficultyList::getAll())
    {
        if (level.name == difficultyName)
        {
            header.difficulty = level;
            return true;
        }
    }

    return false;
}

SaveFile::SaveFile(const std::string& fileName)
    : m_fileName(fileName)
{
}

bool SaveFile::exists() const
{
    // Opening a file for reading fails when the file is not there.
    std::ifstream file(m_fileName);
    return file.is_open();
}

bool SaveFile::readHeader(SaveHeader& header) const
{
    std::ifstream file(m_fileName);
    return readHeaderLines(file, header);
}

bool SaveFile::save(const Player& player, const Dungeon& dungeon) const
{
    // Opening the file for writing empties it, so an older save is replaced.
    std::ofstream file(m_fileName);

    SaveFormat::writeText(file, "file", FILE_START);
    SaveFormat::writeText(file, "name", player.getName());
    SaveFormat::writeNumber(file, "background", static_cast<int>(player.getBackground()));
    SaveFormat::writeText(file, "difficulty", dungeon.getDifficulty().name);

    // Each class writes its own part, so this function does not have to
    // know what is inside a Player or a Dungeon.
    player.save(file);
    dungeon.save(file);

    // The last line shows the file was written to the end and not cut short.
    SaveFormat::writeText(file, "file", FILE_END);

    // close sends anything still waiting to the disk. After that the stream
    // knows if opening the file or any of the writing failed.
    file.close();
    return !file.fail();
}

bool SaveFile::load(Player& player, Dungeon& dungeon) const
{
    std::ifstream file(m_fileName);
    SaveHeader header;
    std::string end;

    // The header was already used to create the player and the dungeon.
    // It is read again here only to get past it. || stops at the first
    // part that fails, so nothing after a damaged line is read.
    if (!readHeaderLines(file, header) || !player.load(file) || !dungeon.load(file))
    {
        return false;
    }

    if (!SaveFormat::readText(file, "file", end) || end != FILE_END)
    {
        return false;
    }

    // Nothing may come after the last line. If getline can still read
    // something, the file has more in it than a save should.
    std::string extra;

    if (std::getline(file, extra))
    {
        return false;
    }

    // The saved position has to be a room the player can really be standing
    // in. isInside is checked first, because getRoom must not be called
    // with a position that is off the grid.
    if (!dungeon.isInside(player.getRow(), player.getCol()))
    {
        return false;
    }

    const Room& room = dungeon.getRoom(player.getRow(), player.getCol());
    return !room.isWall() && room.isVisited() && !room.hasLivingEnemy();
}

void SaveFile::erase() const
{
    // std::remove deletes a file. It wants the name as a C string.
    std::remove(m_fileName.c_str());
}
