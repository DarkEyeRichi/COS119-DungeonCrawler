# Changelog

Progress notes for **Sunken Vault**, a text-based dungeon crawler built as a Visual Studio C++ Console Application.

## Milestone 1 - Foundation (Week 1)

### Added

- Visual Studio C++ console solution in `/dev/SunkenVault`.
- `Input` helpers (`readInt`, `readLine`, `waitForEnter`). Every prompt reads a full line and converts it inside `try/catch`, so letters, symbols, blank lines and out-of-range numbers are rejected with a message instead of breaking the program.
- `Item` class: name, type (potion, weapon or treasure) and value.
- `Enemy` class: name, health, attack power and damage handling.
- `Player` class: health, position on the map and an inventory stored in a `std::vector<Item>`. Attack power includes the bonus from the best weapon carried.
- `Room` class: name, description, items on the floor, visited flag and a pointer to the enemy standing in it.
- `Dungeon` class: the map stored as a 2D vector (`std::vector<std::vector<Room>>`), a 4 x 4 starting layout with solid-rock cells, and an ASCII map printer. Enemies are created with `new` and deleted in the destructor.
- `Game` class: main menu (New Game, How to Play, Quit) and the play loop (Move, Look around, Pick up items, Use item, View character, View map, Quit to main menu).
- Turn-based combat with three choices: attack, use an item, or run back to the previous room.
- **Use item** option in the game menu and in the fight menu. The player picks an item by number, or 0 to cancel.
  - Potions restore health up to the maximum and are removed from the inventory.
  - A potion is not wasted when health is already full.
  - Drinking a potion during a fight takes the turn; cancelling does not.
  - Weapons and treasure explain why they cannot be used.
- `Player::heal`, `Player::removeItem` and `Player::hasItem`.
- **Win condition:** picking up the Vault Crown ends the run with a victory message.

### Design notes

- `main.cpp` only creates a `Game` and runs it. All logic lives in classes with their own `.h` and `.cpp` files.
- The `Dungeon` owns every `Enemy`. A `Room` only points at one, so copying a `Dungeon` is turned off to prevent deleting the same enemy twice.
- No `using namespace std;` anywhere. No `cin.ignore()` or `cin.clear()`.

### Tested

- See `docs/validation/milestone1-testing.md`. All five scripted runs passed.

### Known issue

- The Sunken Vault can be entered from the Quiet Shrine without fighting the Vault Warden at the Tide Gate. (Fixed in Milestone 2.)

### Not built yet

- Random damage and more enemy types.
- Save and Load.

## Milestone 2 (Week 2)

### Fixed

- The Sunken Vault could be entered from the Quiet Shrine without fighting the Vault Warden. The Quiet Shrine and its potion moved one cell west (row 2, column 2) and the cell above the vault (row 2, column 3) is now solid rock. The Tide Gate is the only room next to the vault, so the Vault Warden has to be beaten to reach the crown.

### Added

- `Random` helper (`Random::range`) built on `std::mt19937`, in its own `.h` and `.cpp` file.
- **Random damage:** every hit by the player or an enemy does the attack power give or take 1, and never less than 1. Two fights against the same enemy no longer play out the same way.
- **Move menu shows what is in each direction:** the room name if it has been visited, `unexplored` if not, or why the way is blocked (outer wall or solid rock). A visited room that still has an enemy in it is marked `(enemy here)`.
- Read-only `Dungeon::getRoom`, used by the Move menu so it can look at a room without being able to change it.
- How to Play explains both changes.
- **Quit confirmation:** Quit to main menu asks the player to confirm first, so one wrong key cannot throw away a run. Choosing No goes back to the game with nothing changed.
- **Final score:** when a run ends in a win or a defeat, the game lists the treasure being carried and adds it up in gold. `Player::getTreasureValue` does the adding and `Game::showScore` prints it.
- **Backgrounds:** New Game asks the player to pick Diver (36 health), Guard (attack 5) or Smuggler (starts with a Small Potion and pays less when trading). The menu says what each one changes. `Player` stores the choice in a new `Background` enum.
- **Hidden stashes and traps:** three rooms hide treasure and two rooms have a trap on their items. `Room` stores hidden items and a trap, and `Dungeon::buildLayout` places them.
- **Journal:** four journal pages lie around the vault and tell how it flooded. A new `Journal` class keeps track of the pages found and prints them. Pages are a new item type, `Note`, and go into the journal instead of the inventory.
- **Shrine blessing:** the Quiet Shrine grants one blessing per run: full health, +1 attack, or every room revealed on the map. `Room` has a new `RoomFeature` and a revealed flag, and `Dungeon::revealAll` marks every room.
- **Smuggler's trade:** a ghost in the Smuggler's Cache sells a Small Potion, a Strong Potion and the Smuggler's Cutlass. The player pays with one treasure worth at least the price and gets no change, so buying lowers the final score. A new `Trader` class holds what is for sale and `Dungeon` owns it.
- **Run summary, speed bonus and best score:** the end of a run shows the treasure, a bonus of 3 gold for every move under 25 on a win, and the total. Below that is a summary of the background, rooms explored, enemies beaten, moves taken and journal pages found. `Game` keeps the best score of the session and shows it on the main menu.

### Changed

- **Look around searches the room.** It used to only repeat the room text. Now it also finds hidden items and makes traps safe. Picking up items without looking first sets a trap off.
- **The game menu has more choices.** `7. Read journal` is new. Rooms with something extra to do add an eighth choice, `Pray at the shrine` or `Trade with the smuggler's ghost`, which is only listed while it can be used.
- **Quit to main menu moved from 7 to 0** so it stays the last choice when the menu grows. It matches `0. Cancel` and `0. Leave` in the other menus.
- **The map and the Move menu show revealed rooms.** A room revealed by the shrine is drawn as `~` on the map and listed as `(not visited yet)` in the Move menu.
- **View character shows the background**, and How to Play explains every new feature.

### Tested

- See `docs/validation/milestone2-testing.md`.

### Not built yet

- More enemy types.
- Critical hits and misses, and enemies that drop items.
- Save and Load.

## Milestone 3 (Week 3)

### Added

- **Enemy traits:** `Enemy` has a new `EnemyTrait` enum and each kind of enemy fights differently. The Vault Rat is Quick (the player misses it 30 percent of the time), the Drowned Guard is Armored (blocks 1 damage from every hit), the Bloated Leech is Draining (heals 2 when it hits) and the Vault Warden is Enraged (+2 attack at half health or less). The fight opens with a line that explains the trait.
- **A fourth enemy:** the Bloated Leech (10 health, 3 attack) guards the Flooded Cell.
- **Misses:** every attack has a 10 percent chance to miss, for the player and for the enemy.
- **Critical hits:** a hit can be critical and do double damage. The chance is 15 percent for the player and 10 percent for an enemy.
- **Enemy drops:** an `Enemy` holds a list of `EnemyDrop` (an item and a chance out of 100). A beaten enemy leaves its drops on the floor of the room. The Vault Rat can drop a Tarnished Coin (50 percent), the Drowned Guard drops a Small Potion and can drop the Guard's Signet (50 percent), the Bloated Leech drops a Strong Potion and the Vault Warden drops the Warden's Seal.
- `Combat` class in its own `.h` and `.cpp` file. It runs one fight and returns a `FightResult` (`PlayerWon`, `PlayerLost` or `PlayerRan`). `rollAttack` rolls the miss, the damage and the critical hit for either side and returns them in an `AttackRoll` struct.
- `InventoryMenu` (the Use item menu) and `TradeMenu` (the conversation with the smuggler's ghost), each in its own `.h` and `.cpp` file.
- `Input::readChoice`, which builds the prompt text from the same range it checks.
- A 20 character limit on the player name.
- **Difficulty:** after the background the player picks Low Tide (enemies have 3 less health and 1 less attack), Rising Tide (no change) or High Tide (4 more health and 1 more attack). Each setting is a `Difficulty` struct, in its own `.h` and `.cpp` file, and `DifficultyList::getAll` returns all three. The run summary shows the difficulty.

### Changed

- **Combat moved out of `Game`.** `Game::fight` and `Game::rollDamage` are now the `Combat` class. `Game::useItem` is now `InventoryMenu::useItem` because the game menu and the fight menu both use it.
- **Trading moved out of `Game`.** `Game::tradeWithGhost` and `Game::getTradePrice` are now `TradeMenu`, split into `getPrice`, `showOffers`, `findPayableTreasures`, `choosePayment` and `completeTrade`.
- **Long functions in `Game` were split.** `playGame` hands off to `chooseGameAction` and `doGameAction`. `movePlayer` hands off to `chooseDirection` and `enterRoom`. `pickUpItems` hands off to `triggerTrap` and `describeRoom` to `describeFeature`. `Game.cpp` went from 864 to 711 lines and its longest function from 104 to 46 lines.
- **One function ends a run.** The win and the defeat both call `finishRun`. `showScore` was split into `getSpeedBonus`, `showScore` and `showRunSummary`.
- **Every menu prompt uses `Input::readChoice`.** The range used to be typed twice in each call, once in the text and once in the check.
- **`readInt` explains a rejected entry.** It repeats back what was typed. Input that starts with a number, like `2abc` or `3.5`, says how many characters could be read as a number. A blank line says nothing was typed.
- **Numbers typed into the code became named constants:** the speed bonus, the smuggler's discount, the combat chances and the trait numbers.
- **The fight screen** shows the enemy's health out of its maximum, and the fight loop no longer uses `continue`.
- **The most treasure a run can end with** went from 310 to 365 gold because of the drops.
- **`Dungeon` is built with a `Difficulty`.** `createEnemy` adds the setting's two numbers to every enemy, so the difficulty is applied in one place.
- **The speed bonus depends on the difficulty.** It pays 2, 3 or 5 gold for every move under 25. It used to be a constant of 3.
- How to Play explains misses, critical hits, enemy traits, drops and the difficulty.

### Tested

- See `docs/validation/milestone3-testing.md`.

### Not built yet

- Save and Load.
- The name "Vault Crown" is typed in two files and should be kept in one place.

## Milestone 4 (Week 4)

### Added

- **Save and Load:** Quit to main menu now asks Save and quit, Quit without saving, or Keep playing. The main menu has a Continue choice that shows whose run is saved. The run is kept in `sunken_vault_save.txt`.
- `SaveFile` class in its own `.h` and `.cpp` file. It writes and reads the header (name, background, difficulty) and the first and last lines of the file.
- `SaveFormat` namespace with the functions every class uses to write and read a line of the save file.
- `save` and `load` functions in `Player`, `Journal`, `Room`, `Enemy`, `Trader` and `Dungeon`. Each class saves its own part.
- **Saved top scores:** a new `ScoreBoard` class keeps the five best runs in `sunken_vault_scores.txt`, with the name, background, difficulty and result of each one. The file is read when the game starts and written after a run that makes the board.
- A Top scores choice on the main menu.
- **Endings:** a player who found all 4 journal pages chooses to keep the crown or give it back. There are four endings: The Crown Taker, The Thief Who Knew, The Warden's Rest and Lost to the Vault. The run summary names the ending.
- `EndingScene` namespace and the `Ending` enum in `Ending.h` and `Ending.cpp`.
- Five final screenshots in `/images`.

### Changed

- The dungeon keeps its enemies in a `std::vector<std::unique_ptr<Enemy>>`. The destructor that deleted them is gone, and so are the two lines that turned off copying, because a `unique_ptr` cannot be copied anyway.
- The main menu is now 1 New Game, 2 Continue, 3 How to Play, 4 Top scores, 5 Quit.
- `Game::playGame` was split into `startNewGame`, `continueGame` and `playRun`.
- `Game::finishRun` and `Game::showRunSummary` take an `Ending` and not a `bool`.
- `getBackgroundName(Background)` is a function outside the `Player` class, so a background can be named without a `Player`.
- How to Play is two screens, and it explains saving and the endings.
- The name of the Vault Crown is in one constant, `CROWN_NAME`. The dungeon and the win check both use it.
- The main menu shows the score to beat and who set it. It used to be the best score of the session only.
- The end of a run says what place it got on the score board.
- The score board says "made it out" for a win. It said "took the crown", which is no longer true for every win.

### Fixed

- Use item listed treasure and weapons, which cannot be used. It only lists potions now.
- Quitting in the middle of a run lost the run. It can be saved first.
- The best score was lost when the program closed.
- A save file with extra text after its last line was still loaded. It is refused now.

### Removed

- `Dungeon::~Dungeon()` and the deleted copy constructor and copy assignment.
- `Game::confirmQuit`, replaced by `Game::leaveRun`.
- `Enemy::getTrait`, which nothing called.

### Tested

- See `docs/validation/milestone4-testing.md`.
