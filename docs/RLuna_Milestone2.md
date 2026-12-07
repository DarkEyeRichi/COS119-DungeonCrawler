# Milestone 2 Documentation - Sunken Vault

- **Richard Luna**
- **COS119-O Project and Portfolio I, Week 2 (November 30 to December 6, 2026)**

Sunken Vault is a text-based dungeon crawler built as a Visual Studio C++ Console Application. The code is in `/dev/SunkenVault`. This document explains how the game changed since Milestone 1, so the changes can be understood without reading every file.

Related documents:

- `docs/RLuna-Milestone2-Planning.md` is my planning worksheet for this milestone.
- `docs/changelog/CHANGELOG.md` is the full list of changes.
- `docs/validation/milestone2-testing.md` has the test results.

## Where the game was after Milestone 1

The player could walk around a 4 x 4 map, pick up a sword, potions and treasure, fight three enemies and win by picking up the Vault Crown. It worked, but it had four problems:

1. A bug let the player walk into the Sunken Vault and win without fighting the last enemy.
2. Every fight played out exactly the same way.
3. The player had to guess which directions were open.
4. Every run was the same. There were no choices to make except which way to walk.

Milestone 2 fixes the first three and then adds features that give the player choices.

## Features added this week

| Feature | What the player sees | Issue |
|---|---|---|
| Random damage | Each hit does the attack power give or take 1. With attack 7 a hit does 6, 7 or 8. | #12 |
| Move menu shows each direction | Each direction says the room name, "unexplored", or why it is blocked. A room with an enemy the player ran from says "(enemy here)". | #13 |
| Quit confirmation | Quit to main menu asks Yes or No first. | #14 |
| Final score | A win or a defeat lists the treasure being carried and the total in gold. | #16 |
| Backgrounds | New Game asks who the character was: Diver (36 health), Guard (attack 5) or Smuggler (starts with a Small Potion and pays less when trading). | #24 |
| Hidden stashes and traps | Look around now searches the room. It finds hidden treasure and spots traps. Picking up items without looking first sets a trap off. | #25 |
| Journal | Four journal pages lie around the vault. Read journal shows the pages found and tells how the vault flooded. | #26 |
| Shrine blessing | The Quiet Shrine grants one blessing per run: full health, +1 attack, or the whole map revealed. | #27 |
| Smuggler's trade | A ghost in the Smuggler's Cache sells two potions and a better weapon. The player pays with treasure, which lowers the final score. | #28 |
| Run summary and best score | The end of a run adds a speed bonus for a fast win and shows rooms explored, enemies beaten, moves taken and pages found. The best score of the session is kept on the main menu. | #29 |

## Improvements to existing functionality

- **Bug fix (#11).** The Quiet Shrine sat right above the Sunken Vault, so the player could walk in from the north and skip the Vault Warden. I moved the shrine one cell west and left the cell above the vault as solid rock. The Tide Gate is now the only way in.
- **Look around has a purpose.** In Milestone 1 it only printed the room description again. Now it is how the player finds hidden treasure and avoids traps.
- **The game menu grows with the room.** Read journal is always there. Pray at the shrine and Trade with the smuggler's ghost only show up in the room they belong to, and only while they can still be used.
- **Quit to main menu moved from 7 to 0.** With more choices in the menu, 0 keeps Quit as the last choice. It also matches 0 for Cancel and Leave in the other menus.
- **The map shows more.** Rooms revealed by the shrine are drawn as `~`, and the Move menu lists them as "(not visited yet)".
- **How to Play** explains every feature above.

## Changes to the code structure

Every class still has its own `.h` and `.cpp` file, and `main.cpp` still only creates a `Game` and runs it. Three new files were added this week.

| New | What it is | Why it is separate |
|---|---|---|
| `Random` | A namespace with one function, `Random::range(min, max)`, built on `std::mt19937`. | Random numbers come from one place, the same way all input goes through `Input`. |
| `Journal` | A class that knows which pages were found and holds the text of each page. | The story text and the page tracking do not belong in `Game` or `Player`. `Player` just owns a `Journal`. |
| `Trader` | A class that holds what the ghost has for sale. Each offer is a small `TradeOffer` struct with an item and a price. | The stock is data. Keeping it in its own class leaves `Game` to run the menus. |

Changes to the classes that already existed:

| Class | What changed | Why |
|---|---|---|
| `Game` | New functions for each feature: `rollDamage`, `describeExit`, `confirmQuit`, `showScore`, `recordScore`, `chooseBackground`, `lookAround`, `getRoomActionLabel`, `useRoomAction`, `prayAtShrine`, `tradeWithGhost`, `getTradePrice`. It also stores the best score of the session. | `Game` is the only class that talks to the user, so each new menu is one function here. |
| `Player` | A `Background` enum and a constructor that sets the starting stats from it. `addAttackBonus`, a move counter, `getTreasureValue`, and a `Journal`. | The player owns anything that describes the character or what they carry. |
| `Room` | Hidden items, a trap, a revealed flag, and a `RoomFeature` enum (None, Shrine, Trader) with a used flag. | Each room knows what is special about it. `Game` asks the room and does not keep its own list of special rooms. |
| `Dungeon` | The new layout for the bug fix, a read-only `getRoom`, `revealAll`, counting functions for the run summary, and it owns the `Trader`. `buildLayout` places the stashes, traps, pages and features. | The dungeon already owns the map and the enemies, so everything placed on the map is set up in one function. |
| `Item` | One new type, `Note`, for journal pages. | Pages can lie on the floor and be picked up like any other item. |
| `Enemy`, `Input` | No changes. | Every new prompt reuses `Input::readInt`. |

How the new pieces work together:

- **Picking a background.** `Game::chooseBackground` asks the question and returns a `Background`. `Game` passes it to the `Player` constructor, which changes one starting number or adds a potion.
- **Searching a room.** `Game::lookAround` asks the `Room` if it has an armed trap or hidden items. `Room::disarmTrap` makes the trap safe and `Room::revealHiddenItems` moves the hidden items onto the floor, where the Pick up items option that already existed can take them.
- **Traps.** `Game::pickUpItems` checks `Room::hasArmedTrap` before taking anything. If the trap is still armed the player takes the damage. If that drops health to 0, the play loop ends the run the same way a lost fight does.
- **Journal pages.** A page is an `Item` with the type `Note`, and its value is the page number. `Game::pickUpItems` sends notes to `player.getJournal().addPage()` and everything else to the inventory.
- **Room actions.** Each turn `Game` calls `getRoomActionLabel` for the current room. If it returns text, the menu prints it as choice 8 and `Input::readInt` allows 0 to 8. If not, the prompt only allows 0 to 7, so 8 can never be picked in a room with nothing to offer.
- **Trading.** `Game::tradeWithGhost` lists the offers from `Trader::getOffers`, builds a list of the treasures in the inventory that are worth enough, and swaps one for the item with `Trader::sell`, `Player::removeItem` and `Player::addItem`.
- **Best score.** `Game::showScore` returns the total and `Game::recordScore` compares it with `m_bestScore`. One `Game` object lives for the whole session, so the value is kept from run to run.

Data structures used:

- A 2D vector, `std::vector<std::vector<Room>>`, is still the map.
- `std::vector<Item>` holds the inventory, the items on a room's floor, and now a room's hidden items.
- `std::vector<TradeOffer>` holds what the ghost sells.
- `std::vector<bool>` in `Journal` holds one true or false per page.
- `std::vector<std::size_t>` in the trade menu holds the inventory positions of the treasures that can pay for an item.
- `std::vector<Enemy*>` in `Dungeon` still owns the enemies and deletes them in the destructor.

## Usability improvements

These are the changes that make the game easier for someone else to use.

1. **The Move menu explains each choice before the player makes it.** It used to list North, South, East and West and the player found out about a wall by walking into it.
2. **Every menu that changes the character says what the choice does.** The background menu shows the numbers (36 health instead of 30). The blessing menu shows the current health and attack next to each blessing.
3. **Nothing can be wasted by accident.** Quit asks first. A heal blessing is refused at full health, the same rule potions already had. The shrine and the trade both have a way to leave without choosing.
4. **The menu never shows a choice that does nothing.** Pray at the shrine and Trade with the smuggler's ghost are only listed while they can be used.
5. **Feedback after every action.** A trap tells the player how to avoid one next time. A trade says what was given and what was received. A search says so when there is nothing to find.
6. **The end of a run explains the result.** It lists the treasure, the speed bonus and how it is worked out, a summary of the run, and how the score compares with the best one this session.
7. **Read journal shows missing pages** as "(not found yet)", so the player knows how many are left.

## Input validation

Every prompt in the game goes through `Input::readInt` or `Input::readLine`, which were written in Milestone 1. Each one reads the whole line with `std::getline` and converts it inside `try/catch`. The program does not use `cin.clear()` or `cin.ignore()` anywhere.

This week added four prompts (background, blessing, what to buy, which treasure to pay with) and changed the range of the game menu. All of them call `Input::readInt` with their own range, so no new validation code was needed. I tested each one with letters, symbols, a blank line, a decimal, negative numbers, numbers outside the choices, a number too big for an `int`, and several bad entries in a row. Every bad entry was rejected with a message and the prompt was shown again. Nothing crashed or looped.

## What changed and why

| What changed | Why |
|---|---|
| The Quiet Shrine moved one cell west | So the Vault Warden cannot be skipped. |
| Damage is random | So two fights against the same enemy do not play out the same way. |
| The Move menu describes each direction | So the player is not guessing into walls. |
| Quit asks for confirmation | So one wrong key cannot throw away a run. |
| The run ends with a score | So there is a result to compare one run with another. |
| The player picks a background | So there is a decision to make before the first room, and a reason to play again a different way. |
| Look around searches the room | So the option has a purpose, and careful players are rewarded. |
| Journal pages were added | So the vault has a story, and the dead-end rooms are worth visiting. |
| The shrine grants a blessing | So the player has to decide what they need most: health, attack or information. |
| The ghost trades for treasure | So treasure is a real choice: keep it for the score or spend it to survive. |
| A speed bonus and a run summary were added | So a fast run and a thorough run are both rewarded, and the player can see how they did. |
| The best score is kept for the session | So there is something to beat on the next run. |
| Quit moved from 7 to 0 | So Quit stays last when a room adds a choice to the menu. |
| `Journal` and `Trader` are their own classes | So `Game.cpp` does not hold data that belongs somewhere else. It is still my biggest file. |

## Testing

All testing was done with scripted play-throughs that feed a prepared list of answers into the program. Because damage is random, each fight script sends more attack inputs than a fight can need and was run many times.

- The shortest winning route was run 30 times with each background and won every time.
- A route that visits every room, picks up every item and beats every enemy was run 30 times. It ended with 310 gold in treasure, 13 of 13 rooms, 3 of 3 enemies and 4 of 4 pages every time.
- A defeat was run 20 times to check that no speed bonus is given.
- Each new feature has its own table of inputs and results in `docs/validation/milestone2-testing.md`.

The project builds in Debug x64 with 0 errors and 0 warnings.

## Not built yet

- More enemy types (Issue #15)
- Critical hits and misses (Issue #19)
- Enemies that drop items (Issue #20)
- Save and Load with File I/O (Issue #6). The best score is lost when the program closes until this is done.
