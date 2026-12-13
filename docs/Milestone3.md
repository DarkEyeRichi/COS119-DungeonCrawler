# Milestone 3 Documentation - Sunken Vault

- **Richard Luna**
- **COS119-O Project and Portfolio I, Week 3 (December 7 to December 13, 2026)**

Sunken Vault is a text-based dungeon crawler built as a Visual Studio C++ Console Application. The code is in `/dev/SunkenVault`. This document explains what changed since Milestone 2: the features I added, how the design changed, what I refactored, and how input validation was improved.

Related documents:

- `docs/changelog/CHANGELOG.md` is the full list of changes.
- `docs/validation/milestone3-testing.md` has the test results.
- `docs/RLuna_Milestone2.md` is the Milestone 2 documentation.

## Where the game was after Milestone 2

The game had backgrounds, hidden stashes, traps, a journal, a shrine, a trader and a score. Three things were still weak:

1. **Fights were all the same shape.** The three enemies only differed in their health and attack numbers. Every attack hit, so the only question was how many turns it took.
2. **Winning a fight gave nothing.** An enemy was just something in the way.
3. **`Game.cpp` was doing too much.** It was 864 lines. It held the fight loop, the damage roll, the Use item menu, the whole trading conversation and the score, on top of the menus. Its longest functions were `playGame` (104 lines), `tradeWithGhost` (97 lines) and `movePlayer` (76 lines).

Milestone 3 adds the combat features from my project plan and refactors `Game` so each of those jobs has its own place.

## Features added

| Feature | What the player sees | Issue |
|---|---|---|
| Enemy traits | Each kind of enemy fights differently. The fight starts with one line that says what this enemy does. | #15 |
| A fourth enemy | A Bloated Leech guards the Flooded Cell and its hidden Pearl Necklace. | #15 |
| Misses | Any attack can miss, the player's or the enemy's. | #19 |
| Critical hits | An attack can be a critical hit that does double damage. | #19 |
| Enemy drops | A beaten enemy can leave an item on the floor. Some drops are certain and some are a 50 percent chance. | #20 |
| Clearer fight screen | The enemy's health is shown out of its maximum, for example `Vault Warden health: 15/22`. | #15 |
| Clearer input messages | A rejected entry is repeated back with the reason it was rejected. | #33 |
| Name length limit | The player name can be at most 20 characters. | #33 |
| Difficulty | After the background the player picks Low Tide, Rising Tide or High Tide. It makes every enemy weaker or stronger and changes what the speed bonus pays. | #38 |

### The four enemy traits

| Enemy | Health / attack | Trait | What it does |
|---|---|---|---|
| Vault Rat | 8 / 2 | Quick | Adds 20 to the chance that the player's attack misses (30 percent in total). |
| Drowned Guard | 14 / 4 | Armored | Blocks 1 damage from every hit. A hit always does at least 1. |
| Bloated Leech | 10 / 3 | Draining | Heals 2 health every time it hits the player, up to its maximum. |
| Vault Warden | 22 / 5 | Enraged | Its attack goes up by 2 once its health is at half or less. |

The player has to think about each one differently. The rat wastes turns, the guard makes a weak character much slower, the leech punishes a long fight, and the Vault Warden gets more dangerous the closer it is to losing.

### Misses and critical hits

| Roll | Chance |
|---|---|
| Any attack misses | 10 percent |
| The player's hit is a critical hit | 15 percent |
| An enemy's hit is a critical hit | 10 percent |
| Critical hit damage | 2 times the normal roll |

### Drops

| Enemy | Drop | Chance |
|---|---|---|
| Vault Rat | Tarnished Coin (treasure, 5 gold) | 50 percent |
| Drowned Guard | Small Potion | always |
| Drowned Guard | Guard's Signet (treasure, 20 gold) | 50 percent |
| Bloated Leech | Strong Potion | always |
| Vault Warden | Warden's Seal (treasure, 30 gold) | always |

Drops land on the floor of the room, so the Pick up items choice that already existed takes them. The most treasure a run can end with went from 310 gold to 365 gold, and two of the drops are down to luck, so two runs on the same route can end with different scores.

### Difficulty

I added this on the last day of the week, after the combat work was merged.

| Setting | Enemy health | Enemy attack | Speed bonus for every move under 25 |
|---|---|---|---|
| Low Tide (easier) | 3 less | 1 less | 2 gold |
| Rising Tide (normal) | no change | no change | 3 gold |
| High Tide (harder) | 4 more | 1 more | 5 gold |

Rising Tide is the game exactly as it was tested earlier in the week, so every enemy number in the tables above is the Rising Tide number. On High Tide the Vault Warden has 26 health and 6 attack, and on Low Tide it has 19 and 4. An enemy can never go below 1 health or 1 attack.

The difficulty gives a new player an easier way in and gives a second run something harder to try. A fast win also pays more on a harder setting, so the best score of the session is worth chasing on High Tide.

## Updates to the system design

Every class still has its own `.h` and `.cpp` file and `main.cpp` still only creates a `Game` and runs it. Four new files were added.

| New | What it is | Why it is separate |
|---|---|---|
| `Combat` | A class that runs one fight between the player and one enemy. It holds a reference to each. | The fight rules were inside `Game`. Now `Game` starts a fight and only has to ask how it ended. |
| `InventoryMenu` | A namespace with one function, `useItem`. | The Use item menu is needed in two places, the game menu and the fight menu. Once the fight moved to `Combat` it could not call a private function of `Game`, so the menu needed a home both can reach. |
| `TradeMenu` | A namespace with one public function, `run`, and five small helper functions inside its `.cpp` file. | The trading conversation was 115 lines inside `Game`. `Trader` already held the stock, so the menu that sells it sits next to it. |
| `Difficulty` | A struct with a name, the text for the menu, a change to enemy health, a change to enemy attack and the gold the speed bonus pays for a move. `DifficultyList::getAll` returns the three settings in a `std::vector`. | The numbers for all three settings are in one place, and the menu is printed from the same list the game uses. |

Changes to the classes that already existed:

| Class | What changed | Why |
|---|---|---|
| `Enemy` | A new `EnemyTrait` enum (None, Quick, Armored, Draining, Enraged), a maximum health, and a list of drops stored as `std::vector<EnemyDrop>`. New functions: `getTraitDescription`, `isEnraged`, `getDodgeChance`, `drainHealth`, `addDrop`, `rollDrops`. `getAttackPower` adds the enrage bonus and `takeDamage` now applies armor and returns the damage that got through. | The enemy knows what its own trait does. `Combat` asks the enemy and does not need an `if` for every kind of enemy. |
| `Game` | Lost `fight`, `rollDamage`, `useItem`, `tradeWithGhost` and `getTradePrice`. Gained `chooseGameAction`, `doGameAction`, `finishRun`, `getSpeedBonus`, `showRunSummary`, `describeFeature`, `chooseDirection`, `enterRoom`, `dropLoot`, `triggerTrap` and `chooseDifficulty`. | `Game` now only runs the main menu and the game loop and connects the other classes. |
| `Input` | New `readChoice`, a clearer message in `readInt`, and a maximum length in `readLine`. | See the input validation section below. |
| `Dungeon` | `createEnemy` takes a trait. `buildLayout` gives each enemy its drops and places the Bloated Leech. The constructor takes a `Difficulty`, and `createEnemy` adds its two numbers to every enemy. | The dungeon already creates and owns every enemy, so the difficulty only has to be applied in one function. |
| `Player`, `Room`, `Item`, `Journal`, `Trader`, `Random` | No changes. | The refactor did not need to touch them. |

### Who does what now

| Class or file | Responsibility |
|---|---|
| `Game` | The main menu, the game loop, moving between rooms, room actions and the end of a run. |
| `Combat` | One fight: the fight menu, the turn order, misses, critical hits and the messages. |
| `Enemy` | Its own numbers, what its trait changes, and what it drops. |
| `InventoryMenu` | The Use item menu. |
| `TradeMenu` | The conversation with the smuggler's ghost. |
| `Input` | Every prompt in the game. |
| `Random` | Every random number in the game. |
| `Difficulty` | The numbers for the three difficulty settings. |
| `Dungeon` | The map, and it creates and deletes the enemies and owns the trader. |
| `Room` | What is in one room: items, hidden items, a trap, a feature and a pointer to its enemy. |
| `Player` | Health, attack, position, the inventory and the journal. |
| `Item`, `Journal`, `Trader` | Their own data. |

### How one fight works now

1. `Game::enterRoom` moves the player into the room. If the room has a living enemy it creates a `Combat` with the player and the enemy and calls `run`.
2. `Combat::run` calls `showOpening`, which prints the trait warning from `Enemy::getTraitDescription`. Then it loops: show the fight menu, read the choice, act.
3. An attack calls `Combat::playerAttack`. It calls `rollAttack` with the player's attack power, the miss chance (10 plus `Enemy::getDodgeChance`) and the critical chance.
4. `rollAttack` returns a small struct, `AttackRoll`, that says if the attack hit, if it was critical, and the damage. The enemy's attack uses the same function with its own numbers.
5. `Enemy::takeDamage` takes the armor off and returns what got through, so the message can say how much was blocked.
6. After the enemy hits, `Enemy::drainHealth` heals a draining enemy and returns 0 for every other kind.
7. `run` returns a `FightResult`: `PlayerWon`, `PlayerLost` or `PlayerRan`.
8. Back in `Game::enterRoom`, a win calls `dropLoot`, which calls `Enemy::rollDrops` and puts the items on the floor. Running puts the player back in the room they came from. A loss is handled by the game loop, which sees the player is no longer alive.

### How the difficulty reaches the enemies

1. `Game::playGame` calls `chooseDifficulty`. It prints the menu from `DifficultyList::getAll` and returns the `Difficulty` the player picked.
2. The `Dungeon` is built with that `Difficulty` and keeps a copy of it.
3. Every enemy is made by `Dungeon::createEnemy`. It adds the two changes to the normal health and attack before it calls `new Enemy`. On Rising Tide both changes are 0.
4. At the end of a run `Game::finishRun` asks the dungeon for its difficulty and uses `bonusPerMove` to work out the speed bonus. The run summary prints the name.

`Enemy` and `Combat` did not change for this. An enemy does not know which difficulty it was built for. It only has different numbers.

New data structures and types this week:

- `std::vector<EnemyDrop>` in `Enemy`. An `EnemyDrop` is a struct with an `Item` and a chance out of 100, the same idea as `TradeOffer` from Milestone 2.
- `AttackRoll`, a struct with `hit`, `critical` and `damage`.
- `FightResult` and `EnemyTrait`, two `enum class` types.
- `Difficulty`, a struct, and a `std::vector<Difficulty>` that holds the three settings in menu order.

## Refactoring improvements

This was a cleanup of the code that already worked, not a rewrite. The menus look the same to the player as they did in Milestone 2, apart from the new lines in a fight.

| # | What I changed | Why it is better |
|---|---|---|
| 1 | Moved the fight loop and the damage roll out of `Game` and into the `Combat` class. | Combat rules are in one file. Adding misses and critical hits afterwards only touched `Combat.cpp`. |
| 2 | `Game::fight` returned a `bool` where `false` meant the player ran and `true` meant someone was defeated. `Combat::run` returns a `FightResult` enum. | `if (result == FightResult::PlayerRan)` explains itself. The old `if (!foughtToTheEnd)` needed a comment. |
| 3 | The player's attack and the enemy's attack both call one function, `rollAttack`. | The miss and critical hit rules are written once, so the two sides cannot drift apart. |
| 4 | Moved `useItem` out of `Game` into `InventoryMenu`. | Two menus use it and neither one should own it. |
| 5 | Split `playGame` (104 lines) into `playGame` (44 lines), `chooseGameAction` and `doGameAction`. | The loop now reads as three steps: get the room, ask what to do, do it. |
| 6 | The win and the defeat each had their own copy of "show the score, record it, wait for Enter". Both now call `finishRun`. | The duplicated code is gone, so the two endings cannot get out of step. |
| 7 | `showScore` worked out the bonus, printed the score, printed the run summary and returned the total. It is now `getSpeedBonus`, `showScore` and `showRunSummary`. | Each function does one job, and a function called show no longer returns a number. |
| 8 | Split `movePlayer` into `movePlayer`, `chooseDirection` and `enterRoom`. Took `triggerTrap` out of `pickUpItems` and `describeFeature` out of `describeRoom`. | Shorter functions with names that say what the step is. |
| 9 | Moved the trading conversation out of `Game` into `TradeMenu` and split it into `getPrice`, `showOffers`, `findPayableTreasures`, `choosePayment` and `completeTrade`. | The old function was 97 lines with a flag and three `continue` statements. `TradeMenu::run` is 45 lines with no flag and no `continue`. |
| 10 | The quit choice in the game menu was handled by `default:` in the switch. It is now `case 0:`. | The code says which choice it is handling. |
| 11 | Added `Input::readChoice`. Every menu prompt typed its range twice, once in the text `"(1-5)"` and once in the numbers that were checked. | The prompt text is now built from the same two numbers that are checked, so a prompt can never say one range and allow another. Eleven prompts use it. |
| 12 | Replaced numbers typed into the code with named constants: `BONUS_MOVE_LIMIT`, `BONUS_PER_MOVE` (which later moved into the difficulty settings), `SMUGGLER_DISCOUNT`, `LOWEST_PRICE`, `MAX_NAME_LENGTH`, the four chances in `Combat.cpp` and the four trait numbers in `Enemy.cpp`. | The balance of the game can be tuned in one place, and the name says what the number is for. |
| 13 | Renamed `charactersUsed` to `processedCharacters` in `readInt`, and gave the moved functions names that fit their new home (`Combat::run`, `TradeMenu::run`, `getPrice`). | The names match what the code does. |
| 14 | Grouped the declarations in `Game.h` under comments: main menu, one run, end of a run, rooms, moving, items. | The header reads like a table of contents for the class. |
| 15 | Rewrote the fight loop in `Combat::run` without `continue`. One `bool` says if the turn was used, and the enemy attacks only when it was and the enemy is still alive. The win message is printed in one place after the loop. | The loop reads from top to bottom, and there is one exit for a win where there were two. |

The result in numbers:

| | Milestone 2 | Milestone 3 |
|---|---|---|
| `Game.cpp` | 864 lines | 711 lines after the refactor, even with the new drop code in it. 740 with the difficulty menu added afterwards |
| Longest function in `Game` | 104 lines (`playGame`) | 46 lines (`movePlayer` and `prayAtShrine`) |
| Places that type a prompt's range twice | 10 | 0 |
| Source files | 21 | 27 after the refactor, 29 with `Difficulty` |

One cleanup I found and left for Week 4: the name "Vault Crown" is typed in both `Game.cpp` and `Dungeon.cpp` (Issue #36).

## Input validation improvements

Every prompt in the game goes through the `Input` helpers. Nothing reads from `std::cin` anywhere else, and the program does not use `cin.clear()` or `cin.ignore()`.

### How `readInt` works

1. `std::getline` reads the whole line, so nothing is left behind in the input stream.
2. The line is trimmed and passed to `std::stoi` inside a `try` block, together with the address of a `std::size_t` variable named `processedCharacters`.
3. `std::stoi` fills that variable in with how many characters it turned into the number. For `2abc` it returns 2 and sets `processedCharacters` to 1.
4. If `processedCharacters` is not the same as the length of the line, part of the line was not a number, so the function throws `std::invalid_argument` itself.
5. If the number is outside the range, it throws `std::out_of_range`.
6. Each `catch` block prints a message and the loop asks again.

Without step 4, `2abc` would be accepted as 2 and `3.5` would be accepted as 3. At the fight menu, 3 is Run, so `3.5` would have made the player run away.

### What changed this week

- **The message uses the processed count.** `readInt` already counted the processed characters, but every bad entry got the same message. Now input that starts with a number says how much of it counted. The variable is declared before the `try` block so the `catch` block can read it.
- **A blank line has its own message**, "Nothing was typed."
- **Long input is shortened** to 20 characters before it is repeated back, so a pasted paragraph does not fill the screen.
- **`readChoice` was added** and every menu prompt was moved over to it (refactoring item 11 above). All eleven number prompts still end up in the one `readInt` function.
- **`readLine` takes a maximum length.** The name prompt rejects a blank name and a name over 20 characters.

### What each kind of input does

Tested at the main menu, which allows 1 to 3.

| Input | Result | Message |
|---|---|---|
| `5abc` | Rejected | "5abc" is not a whole number. Only the first 1 of its 4 characters could be read as a number. |
| `abc5` | Rejected | "abc5" is not a whole number. |
| `3.5` | Rejected | "3.5" is not a whole number. Only the first 1 of its 3 characters could be read as a number. |
| `-1` | Rejected | That number is not one of the choices. |
| `banana` | Rejected | "banana" is not a whole number. |
| `2abc` | Rejected | "2abc" is not a whole number. Only the first 1 of its 4 characters could be read as a number. |
| `!@#` | Rejected | "!@#" is not a whole number. |
| blank line | Rejected | Nothing was typed. |
| `99` | Rejected | That number is not one of the choices. |
| `99999999999` | Rejected | That number is not one of the choices. (Too big for an `int`, so `std::stoi` throws `std::out_of_range`.) |
| `2 3` | Rejected | "2 3" is not a whole number. Only the first 1 of its 3 characters could be read as a number. |
| `0x3`, `1e0` | Rejected | Only the first 1 of its 3 characters could be read as a number. |
| `2` | Accepted | |
| ` 2 ` with spaces around it | Accepted | The spaces are trimmed first. |
| `+2`, `03` | Accepted as 2 and 3 | These are whole numbers in the range, written a different way. |

Every message ends with "Please type a number from 1 to 3." using the range of that prompt.

I sent the same nine bad entries (`5abc`, `abc5`, `3.5`, `-1`, `banana`, `!@#`, `99`, `2abc` and a blank line) to every number prompt in the game: the main menu, the background menu, the difficulty menu, the game menu, the Move menu, the Use item menu, the fight menu, the shrine menu, both trade menus and the quit confirmation. Each prompt rejected all nine, showed the prompt again, and the run still ended in a win. Nothing crashed or looped.

## What changed and why

| What changed | Why |
|---|---|
| Combat calculations moved out of `Game` and into the `Combat` class | To separate responsibilities. `Game` runs the menus and `Combat` runs a fight. |
| Each enemy has a trait | So the four fights need four different plans, and the numbers are not the only difference. |
| A fourth enemy guards the Flooded Cell | So the Pearl Necklace has to be earned, and the draining trait has an enemy. |
| Attacks can miss and can be critical hits | So a fight is not decided before it starts. A weak character can get lucky and a strong one can get into trouble. |
| Enemies drop items | So winning a fight is a reward and not only a cost. The optional fights now pay for themselves with a potion. |
| The enemy holds the rules for its own trait | So adding a new kind of enemy means changing `Enemy`, not hunting through `Combat`. |
| `playGame`, `movePlayer`, `showScore` and the trading function were split up | They were each doing several jobs and were hard to read from top to bottom. |
| The end of a run goes through `finishRun` | To remove two copies of the same code. |
| Trading moved to `TradeMenu`, Use item to `InventoryMenu` | So `Game.cpp` stops growing every time a menu is added. |
| `readChoice` builds the prompt from its range | So the text of a prompt and the numbers it accepts cannot disagree. |
| Rejected input is repeated back with the reason | So the player can see what they typed and what was wrong with it. |
| The player name has a maximum length | So a very long name cannot break up the menus and the run summary. |
| Chances and bonuses are named constants | So the game can be balanced without searching for bare numbers. |
| The player picks a difficulty at New Game | So a new player has an easier way in, and a second run has something harder to try. |
| The speed bonus for a move comes from the difficulty | So a fast win on a harder setting is worth more than the same win on an easier one. |

## Testing

All testing was done with scripted play-throughs that feed a prepared list of answers into the program. Fights are more random than before, so every fight script sends more attack inputs than a fight can need and each script was run many times.

- A route that visits every room and beats all four enemies was run 100 times: 99 wins, and every win showed 13 of 13 rooms, 4 of 4 enemies and 4 of 4 pages. The totals were 367, 372, 387 or 392 gold depending on which of the two luck drops fell. Each of those drops fell in 48 of the 99 wins.
- Over those 100 runs the player missed the Vault Rat 68 times in 195 attacks (35 percent) and missed the other enemies 9 percent of the time. 15 percent of the player's hits and 10 percent of the enemies' hits were critical. Normal hits, critical hits, armor, draining and the enrage bonus all produced only the damage numbers they should.
- The shortest route was run 60 times with each background using only Attack: the Diver won 59, the Guard 57 and the Smuggler 54. The Smuggler won 59 of 60 when the script also healed at the shrine and drank a potion before the Vault Warden. A player who only attacks can lose on the main route now. In Milestone 2 that route was won 30 times out of 30.
- A route with no sword and no healing was run 30 times to check the end of a run after the refactor. 27 runs ended in defeat, each with the score, the run summary and no speed bonus.
- Bad input was sent to every prompt (see above).
- After the difficulty choice was added, the every-room route was run 100 times on each setting. Low Tide won 100, Rising Tide won 99 and High Tide won 76. Rising Tide gave the same enemy numbers and the same four totals as before the change. On the other two settings the enemy health shown in the fights and the damage the enemies did matched the setting.

The full tables are in `docs/validation/milestone3-testing.md`. The project builds in Debug x64 with 0 errors and 0 warnings.

## Not built yet

- Save and Load with File I/O (Issue #6). The best score is still lost when the program closes.
- Keeping the Vault Crown name in one place (Issue #36).
