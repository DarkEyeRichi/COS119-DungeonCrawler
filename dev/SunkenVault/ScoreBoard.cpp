#include "ScoreBoard.h"

#include <fstream>
#include <iostream>
#include <sstream>
#include <stdexcept>

// How many runs the board keeps.
const std::size_t MAX_ENTRIES = 5;

// Each run is one line in the file, with this character between the parts:
// score|won or fell|background|difficulty|name
const char SEPARATOR = '|';

// The two words that can be in the second part of a line.
const std::string WON_TEXT = "won";
const std::string FELL_TEXT = "fell";

// Turns one line of the file into a ScoreEntry. Returns false when the line
// is damaged, so a file that was edited by hand cannot crash the game.
static bool parseEntry(const std::string& line, ScoreEntry& entry)
{
    // A stringstream lets getline split the text the same way it would
    // split a file. Each call reads up to the next separator.
    std::istringstream parts(line);
    std::string scoreText;
    std::string resultText;

    std::getline(parts, scoreText, SEPARATOR);
    std::getline(parts, resultText, SEPARATOR);
    std::getline(parts, entry.background, SEPARATOR);
    std::getline(parts, entry.difficulty, SEPARATOR);

    // The name is last and takes the rest of the line, because the player is
    // allowed to type the separator in a name.
    std::getline(parts, entry.playerName);

    if (entry.background.empty() || entry.difficulty.empty() || entry.playerName.empty())
    {
        return false;
    }

    if (resultText != WON_TEXT && resultText != FELL_TEXT)
    {
        return false;
    }

    entry.won = (resultText == WON_TEXT);

    try
    {
        // The same check the menus use: the whole text has to be the number.
        std::size_t processedCharacters = 0;
        entry.score = std::stoi(scoreText, &processedCharacters);

        return processedCharacters == scoreText.length() && entry.score > 0;
    }
    catch (const std::invalid_argument&)
    {
        return false;
    }
    catch (const std::out_of_range&)
    {
        return false;
    }
}

ScoreBoard::ScoreBoard(const std::string& fileName)
    : m_fileName(fileName)
{
    load();
}

void ScoreBoard::load()
{
    std::ifstream file(m_fileName);
    std::string line;

    // If the file could not be opened, getline fails right away and the
    // board stays empty. That is what happens the first time the game runs.
    while (std::getline(file, line))
    {
        ScoreEntry entry;

        if (parseEntry(line, entry))
        {
            // add keeps the order and the limit, so the file does not have
            // to be trusted for either of them.
            add(entry);
        }
    }
}

bool ScoreBoard::isEmpty() const
{
    return m_entries.empty();
}

const ScoreEntry& ScoreBoard::getBest() const
{
    return m_entries[0];
}

int ScoreBoard::add(const ScoreEntry& entry)
{
    // Walk down the board past every score that is as good or better. On a
    // tie the older run keeps the higher place.
    std::size_t place = 0;

    while (place < m_entries.size() && m_entries[place].score >= entry.score)
    {
        ++place;
    }

    if (place >= MAX_ENTRIES)
    {
        return 0;
    }

    m_entries.insert(m_entries.begin() + place, entry);

    if (m_entries.size() > MAX_ENTRIES)
    {
        m_entries.pop_back();
    }

    // The vector starts at 0 and the board starts at 1.
    return static_cast<int>(place) + 1;
}

bool ScoreBoard::save() const
{
    // Opening the file for writing empties it, so the whole board is
    // written again every time.
    std::ofstream file(m_fileName);

    for (const ScoreEntry& entry : m_entries)
    {
        file << entry.score << SEPARATOR
             << (entry.won ? WON_TEXT : FELL_TEXT) << SEPARATOR
             << entry.background << SEPARATOR
             << entry.difficulty << SEPARATOR
             << entry.playerName << "\n";
    }

    // close sends anything still waiting to the disk. After that the stream
    // knows if opening the file or any of the writing failed.
    file.close();
    return !file.fail();
}

void ScoreBoard::print() const
{
    std::cout << "\n--- Top scores ---\n";

    if (m_entries.empty())
    {
        std::cout << "No scores yet. Finish a run with some treasure to get on the board.\n";
        return;
    }

    for (std::size_t i = 0; i < m_entries.size(); ++i)
    {
        const ScoreEntry& entry = m_entries[i];

        std::cout << (i + 1) << ". " << entry.score << " gold - " << entry.playerName
                  << " the " << entry.background << ", " << entry.difficulty << ", "
                  << (entry.won ? "took the crown" : "fell in the vault") << "\n";
    }
}
