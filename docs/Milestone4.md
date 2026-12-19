# Milestone 4 Documentation - Sunken Vault

- **Richard Luna**
- **COS119-O Project and Portfolio I, Week 4 (December 14 to December 18, 2026)**

Sunken Vault is a text-based dungeon crawler built as a Visual Studio C++ Console Application. The code is in `/dev/SunkenVault`. This document explains the final changes to the game: the features I added, what I refactored, the bugs I fixed, the usability changes, and how the finished game was tested.

Related documents:

- `docs/changelog/CHANGELOG.md` is the full list of changes.
- `docs/validation/milestone4-testing.md` has the test results.
- `docs/Milestone3.md` is the Milestone 3 documentation.

## Where the game was after Milestone 3

The game could be played from start to finish, but six things were still missing or weak:

1. **A run could not be saved.** Quitting in the middle threw the whole run away.
2. **The best score was forgotten** every time the program closed.
3. **Every win ended the same way**, even for a player who had found the whole journal.
4. **The dungeon created its enemies with `new`** and had to delete each one in its destructor.
5. **Use item listed things that cannot be used.**
6. **The name of the Vault Crown was typed in two files.**

### Instructor feedback I applied

The feedback on Milestone 3 told me what to prioritize in the final milestone.

| Feedback | What I did | Issue |
|---|---|---|
| Save and load | A run can be saved from the quit menu and continued from the main menu. | #6 |
| Persistent high scores | The five best runs are kept in a file and read back when the game starts. | #41 |
| The remaining cleanup I had already identified | The crown name is in one constant, the enemies are held in `unique_ptr`, Use item only lists potions, and a function that nothing called was removed. | #36, #44, #42, #47 |
| Make the workflow show the same care as the application | Every change this week started as an Issue on the board, was committed on `dev`, and reached `main` through a pull request. Ideas for later are in the Backlog and not mixed in with the finished work. | #41 to #51 |

### What I planned at the end of Week 3

My Week 3 stand-up listed what I wanted to do next. This is what happened to each thing.

| Plan | What I did | Issue |
|---|---|---|
| Save and Load with File I/O | A run can be saved from the quit menu and continued from the main menu. | #6 |
| Keep the best score when the program closes | The five best runs are kept in a file and read back when the game starts. | #41 |
| Keep the name of the Vault Crown in one place | It is one constant that the dungeon and the win check both use. | #36 |
| A last round of testing and cleanup | The enemies are held in `unique_ptr`, Use item only lists potions, and the whole game was replayed. | #44, #42, #45 |

## Final features added

| Feature | What the player sees | Issue |
|---|---|---|
| Save and quit | Quit to main menu asks: Save and quit, Quit without saving, or Keep playing. | #6 |
| Continue | The main menu has a Continue choice. It shows whose run is saved, for example `2. Continue - Richard the Guard, Rising Tide`. | #6 |
| Saved top scores | The five best runs are still there after the game is closed. The main menu shows the score to beat and has a Top scores choice. | #41 |
| Endings | A player who found all 4 journal pages chooses what to do with the crown. There are four endings, and the run summary names the one the run got. | #43 |

### How Save and Load works

The run is saved in a text file called `sunken_vault_save.txt`. Every line is `label=value`:

```
file=Sunken Vault save 1
name=Richard
background=1
difficulty=Rising Tide
health=30
attack=5
row=1
col=0
moves=1
inventory=1
item=1|3|Rusty Sword
page=0
...
room=Entry Hall
visited=1
revealed=0
featureUsed=0
trapArmed=0
floor=0
hidden=0
...
enemy=Vault Rat
enemyHealth=8
...
file=end of save
```

These lines are from a real save, one move into a run. An item is one line with its type, its value and its name. A list of items starts with a line that says how many there are, like `inventory=1` or `floor=0`.

Each class writes and reads its own lines:

| Class | What it saves |
|---|---|
| `SaveFile` | The first and last lines, and the header: name, background and difficulty. |
| `Player` | Health, attack, position, moves and the inventory. |
| `Journal` | Which pages have been found. |
| `Room` | Visited, revealed, feature used, trap armed, the items on the floor and the hidden items. |
| `Enemy` | Health. 0 means it was already beaten. |
| `Trader` | What is still for sale and the price of each thing. |
| `Dungeon` | Nothing of its own. It asks every room, every enemy and the trader to save. |

All of them use the same small set of functions in `SaveFormat` (`writeNumber`, `readNumber`, `writeItems`, `readItems` and so on), so the format is decided in one place.

Loading happens in this order:

1. `SaveFile::readHeader` reads the name, the background and the difficulty. They are at the top because a `Player` cannot be created without a name and a background, and a `Dungeon` cannot be built without a difficulty.
2. `Game::continueGame` creates a `Player` and a `Dungeon` from the header. The dungeon builds its normal layout.
3. `SaveFile::load` then lets the player and the dungeon read the rest of the file, which replaces everything that changed during the run.
4. The saved position is checked. It has to be a room that was visited, is not solid rock and has no living enemy in it.

Every read function returns `false` when a line is not what was expected: the wrong label, text where a number should be, a number outside its range, a room or enemy name that does not match, or a file that ends early. The load stops at the first `false`. The half-loaded player and dungeon are local variables, so they are thrown away and the game goes back to the main menu with a message. A damaged file never reaches the game.

Other rules:

- A missing file is not an error. Continue says there is no saved run yet and explains how to make one.
- If the file cannot be written, the player is told and stays in the run, so nothing is lost.
- There is one save. Saving again replaces it.
- When a run that was loaded from the save ends in a win or a defeat, the save is removed. Without that, the same save could be loaded and won again and again to fill the score board.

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

Both files are created in the folder the game is started from. From Visual Studio that is `/dev/SunkenVault`, so both file names are in `.gitignore`.

### The endings

| Ending | How to get it | Score |
|---|---|---|
| The Crown Taker | Take the crown without all 4 journal pages. This is the win from earlier milestones, with one new line that says the journal had more to tell. | Crown counts (200 gold). |
| The Thief Who Knew | Find all 4 pages, then choose to keep the crown. | Crown counts. |
| The Warden's Rest | Find all 4 pages, then choose to give the crown back. | Crown does not count, so the score is 200 lower. |
| Lost to the Vault | Health reaches 0. | Treasure only, no speed bonus. |

The choice only appears for a player who has read the whole journal, because the journal is what explains whose crown it is. `EndingScene::chooseWinEnding` decides which ending a win is, `EndingScene::show` prints its text, and the run summary prints `Ending:` with its name.

## Refactoring improvements

| What changed | Why | Issue |
|---|---|---|
| The enemies are in a `std::vector<std::unique_ptr<Enemy>>`. | They were created with `new` and deleted in `~Dungeon()`. It worked, but only as long as I never forgot a `delete`. A `unique_ptr` deletes its enemy on its own, so the destructor and the two lines that turned off copying are gone. | #44 |
| Rooms still keep a plain `Enemy*`. | A room only looks at the enemy standing in it and does not own it. `createEnemy` returns `m_enemies.back().get()`, which is a plain pointer to the enemy the `unique_ptr` owns. | #44 |
| Each class has its own `save` and `load`. | `Game` and `SaveFile` do not need to know what is inside a `Player` or a `Room`, and the private members stay private. | #6 |
| `playGame` was split into `startNewGame`, `continueGame` and `playRun`. | A new run and a loaded run are set up differently but play the same way, so both now call the same loop. | #6 |
| `getBackgroundName(Background)` is a function outside the `Player` class. | The main menu has to print the background of the saved run without creating a `Player`. `Player::getBackgroundName()` calls the same function, so the three words are still only typed once. | #6 |
| The ending text is in `EndingScene`, in its own file. | `finishRun` takes an `Ending` and not a `bool`, so the win and the defeat still share one function. | #43 |
| `Game` has a `ScoreBoard` object in place of `m_bestScore` and `m_hasBestScore`. | Sorting, limiting, reading and writing the scores is its own job, so it has its own class. | #41 |
| The name "Vault Crown" is in one constant, `CROWN_NAME` in `Dungeon.h`. | It was typed in `Dungeon.cpp` and again in the win check in `Game.cpp`. If one had changed and not the other, the game could not be won. | #36 |
| `Enemy::getTrait()` was removed. | Nothing called it. The enemy applies its own trait in its own functions, and `Combat` only asks for the trait description. I found it by checking every function in the headers for a caller. | #47 |

The project went from 29 source files to 37. The new ones are `ScoreBoard`, `SaveFile`, `SaveFormat` and `Ending`, each with a `.h` and a `.cpp` file. `Game.cpp` is 910 lines, up from 740, because it has the two new menus and the Continue choice. Its longest function is 48 lines.

### Pointers and references in the final version

| Where | What is used | Why |
|---|---|---|
| `Dungeon::m_enemies` | `std::unique_ptr<Enemy>` | The dungeon owns the enemies and they are deleted with it. |
| `Room::m_enemy` | `Enemy*` | The room points at an enemy it does not own. `nullptr` means the room is empty. |
| `Combat(Player&, Enemy&)` | references | The fight changes the real player and the real enemy. |
| `Dungeon::getRoom` | `Room&` and `const Room&` | Callers change the real room, or only look at it. |
| `save(std::ostream&)` and `load(std::istream&)` | references to streams | Every class writes to and reads from the same open file. A stream cannot be copied. |
| `readNumber(..., int& number)` | reference parameter | The function returns true or false and hands the number back through the reference. |

## Bug fixes

| Bug | Fix | Issue |
|---|---|---|
| Use item listed every item being carried, and picking treasure or a weapon only printed that it cannot be used. | Only potions are listed. The menu remembers where each potion sits in the inventory, so choice 2 still drinks the right one when there is a sword or treasure in between. | #42 |
| Quitting in the middle of a run lost the run. | The quit menu offers Save and quit. | #6 |
| A save file with extra text after its last line was still loaded. | `SaveFile::load` checks that the end line is the last thing in the file. I found this with the damaged-file test. | #6 |
| The best score was lost when the program closed. | The score board is kept in a file. | #41 |
| The score board said "took the crown" for every win. | With the new endings a win can end without the crown, so the board now says "made it out". I found this while testing the endings. | #43 |
| How to Play was longer than the console window, so the first lines scrolled away. | It is split into two screens with a pause between them. | #45 |

The bugs fixed in earlier milestones were checked again on the final build. They are listed in the testing notes.

## Usability updates

- The main menu shows the score to beat and whose run is saved, before the player chooses anything.
- Continue with no save explains how to make one. Continue with a damaged save says so and that nothing was changed.
- The quit menu says what each choice does and that saving replaces the run saved before.
- A save that fails keeps the player in the run.
- Use item is a short list, which matters most in the middle of a fight. With no potions it says so and does not ask for a number.
- The end of a run names the ending and says what place the run got on the score board.
- A win without the whole journal hints that the journal had more to tell, so the player knows there is another ending to find.
- How to Play is two screens, and it explains saving and the endings.

## Final testing

The full results are in `docs/validation/milestone4-testing.md`. In short, on the final build:

| Test | Result |
|---|---|
| Whole game on every difficulty and background | 120 runs, every one ended in a win or a normal defeat. |
| Save, close the program and continue after every step of a full run | Won on all three difficulties with the same totals as an unbroken run. |
| Damaged save files | 1,787 files. Every one was refused or loaded without a crash. |
| Bad input on every prompt | 13 prompts. Every bad entry was rejected and the prompt was asked again. |
| Every menu choice, both ways of quitting, and input closing | All behaved as expected, and the program always ended with exit code 0. |
| Bugs fixed in earlier weeks | Still fixed. |
| After the last cleanup (#47) | 36 more full runs and the menu, save and bad-input checks, all passed. |

## Screenshots

| File | What it shows |
|---|---|
| `images/final-build.png` | The solution rebuilt with 0 warnings and 0 errors. |
| `images/final-run.png` | The main menu and the start of a new run. |
| `images/final-features-save-and-continue.png` | Save and quit, the Continue line on the main menu, and the run loaded again. |
| `images/final-features-endings.png` | The choice at the crown, the ending, the final score and the run summary. |
| `images/final-features-error-handling.png` | Bad input rejected at the main menu, a damaged save file refused, and the saved top scores. |

![The game running](../images/final-run.png)

## What I would do next

These are not needed for the final version. They are Issues #48 to #51 in the Backlog on the project board, apart from the finished work in Done.

- More than one save slot, and saving without leaving the run.
- A second floor with new rooms and enemies.
- More endings, for example for a player who avoids every fight they can.
- Reading the map from a file, so a new dungeon does not need a code change.
