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
