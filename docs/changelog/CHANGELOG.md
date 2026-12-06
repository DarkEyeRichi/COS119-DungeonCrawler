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

### Tested

- See `docs/validation/milestone2-testing.md`.

### Not built yet

- More enemy types.
- Save and Load.
