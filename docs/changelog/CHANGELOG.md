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
- `Game` class: main menu (New Game, How to Play, Quit) and the play loop (Move, Look around, Pick up items, View character, View map, Quit to main menu).
- Turn-based combat with two choices: attack, or run back to the previous room.

### Design notes

- `main.cpp` only creates a `Game` and runs it. All logic lives in classes with their own `.h` and `.cpp` files.
- The `Dungeon` owns every `Enemy`. A `Room` only points at one, so copying a `Dungeon` is turned off to prevent deleting the same enemy twice.
- No `using namespace std;` anywhere. No `cin.ignore()` or `cin.clear()`.

### Not built yet (at the end of Milestone 1)

- Using potions from the inventory.
- A win condition for reaching the vault.
- Random damage and more enemy types.
- Save and Load (planned for Week 4).

## Milestone 2 - Core Development (in progress)

### Added

- **Use item** option in the game menu and in the fight menu. The player picks an item by number, or 0 to cancel.
  - Potions restore health up to the maximum and are removed from the inventory.
  - A potion is not wasted when health is already full.
  - Drinking a potion during a fight takes the turn; cancelling does not.
  - Weapons and treasure explain why they cannot be used.
- `Player::heal`, `Player::removeItem` and `Player::hasItem`.
- **Win condition:** picking up the Vault Crown ends the run with a victory message.

### Changed

- The game menu now has 7 options (Use item is 4, Quit to main menu is 7) and the fight menu has 3 (Attack, Use item, Run).
- How to Play explains potions and how to win.

### Tested

- Empty inventory, invalid and out-of-range item numbers, cancel, potion at full health, potion below full health, potion during a fight, and winning with the crown. All passed.

### Known issue

- The Sunken Vault can be entered from the Quiet Shrine without fighting the Vault Warden at the Tide Gate.
