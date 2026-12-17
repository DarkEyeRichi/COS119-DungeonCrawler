# Milestone 4 Documentation - Sunken Vault

- **Richard Luna**
- **COS119-O Project and Portfolio I, Week 4 (December 14 to December 18, 2026)**

Sunken Vault is a text-based dungeon crawler built as a Visual Studio C++ Console Application. The code is in `/dev/SunkenVault`. This document explains the final changes to the game. I am adding to it as each part gets finished during the week.

Related documents:

- `docs/changelog/CHANGELOG.md` is the full list of changes.
- `docs/validation/milestone4-testing.md` has the test results.
- `docs/Milestone3.md` is the Milestone 3 documentation.

## Final features added

| Feature | What the player sees | Issue |
|---|---|---|
| Saved top scores | The five best runs are still there after the game is closed. The main menu shows the score to beat and has a Top scores choice. | #41 |

### How the score file works

The scores are in a text file called `sunken_vault_scores.txt`, with one run on each line:

```
386|won|Guard|Rising Tide|Rich
```

1. When the program starts, `Game` creates a `ScoreBoard`, and its constructor reads the file one line at a time.
2. Each line is split at the `|` characters. The name is last and takes the rest of the line, because a player is allowed to type `|` in a name.
3. The score is converted with `std::stoi` in a try/catch block and checked with the number of processed characters, the same way the menus check input. A line that is damaged is skipped.
4. At the end of a run, `ScoreBoard::add` walks down the list to find the place for the new score. On a tie the older run stays ahead. If there are more than five, the last one drops off.
5. `ScoreBoard::save` writes the whole list again. It returns false if that failed, and the game tells the player instead of stopping.

A missing file is not an error. It only means nobody has finished a run yet.

The file is created in the folder the game is started from. From Visual Studio that is `/dev/SunkenVault`, so the file name is in `.gitignore`.

## Refactoring improvements

| What changed | Why | Issue |
|---|---|---|
| The name "Vault Crown" is in one constant, `CROWN_NAME` in `Dungeon.h`. | It was typed in `Dungeon.cpp` and again in the win check in `Game.cpp`. If one had changed and not the other, the game could not be won. | #36 |
| `Game` has a `ScoreBoard` object in place of `m_bestScore` and `m_hasBestScore`. | Sorting, limiting, reading and writing the scores is its own job, so it has its own class. | #41 |

## Bug fixes

| Bug | Fix | Issue |
|---|---|---|
| Use item listed every item being carried, and picking treasure or a weapon only printed that it cannot be used. | Only potions are listed. The menu remembers where each potion sits in the inventory, so choice 2 still drinks the right one when there is a sword or treasure in between. | #42 |

## Usability updates

- Use item is a short list, which matters most in the middle of a fight. With no potions it says so and does not ask for a number.
- The main menu shows the score to beat and who set it.
- The end of a run says what place it got on the score board.
- How to Play explains where the scores are kept.

## Still to do this week

- Save and Load (#6)
- Endings that depend on what the player did (#43)
- `unique_ptr` for the enemies (#44)
- Replay every menu path on the finished game (#45)
