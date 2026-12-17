#pragma once

#include <string>
#include <vector>

// One finished run on the score board.
struct ScoreEntry
{
    int score = 0;
    bool won = false;
    std::string background;
    std::string difficulty;
    std::string playerName;
};

// The best runs, highest score first. They are kept in a text file, so they
// are still there the next time the game is started.
class ScoreBoard
{
public:
    // Reads the scores that earlier sessions saved in this file. A missing
    // file is fine and gives an empty score board.
    ScoreBoard(const std::string& fileName);

    bool isEmpty() const;

    // The highest score. Check isEmpty first, an empty board has no best run.
    const ScoreEntry& getBest() const;

    // Puts a run in its place on the board and drops whatever falls off the
    // end. Returns the place it got (1 is the best), or 0 when the score was
    // too low to get on the board.
    int add(const ScoreEntry& entry);

    // Writes the board to the file. Returns false when that did not work,
    // for example because the folder cannot be written to.
    bool save() const;

    // Prints the board as a numbered list.
    void print() const;

private:
    void load();

    std::string m_fileName;
    std::vector<ScoreEntry> m_entries;
};
