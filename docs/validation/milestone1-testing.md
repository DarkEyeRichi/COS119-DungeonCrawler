# Milestone 1 - Testing Notes

**Build tested:** Debug | x64, Visual Studio 2022 toolset (v143), built with MSBuild on 2026-11-29.
**Result:** compiled with 0 errors and 0 compiler warnings.

**How it was tested:** five scripted play-throughs. Each one fed a prepared list of answers into the program, one line per prompt, and the output was checked against what was expected.

Runs 1 to 3 were made before **Use item** was added, when the game menu had 6 options and the fight menu had 2. Runs 4 and 5 use the current menus (7 options and 3 options).

## Run 1 - Full walkthrough with invalid input mixed in

| Where | Input | Expected | Result |
|---|---|---|---|
| Main menu | `potato` | Rejected, asked again | Pass |
| Name prompt | blank line, then spaces only | Rejected, asked again | Pass |
| Game menu | `abc`, `2.5` | "not a whole number", asked again | Pass |
| Game menu | `0`, `7`, `-3` | "not one of the choices", asked again | Pass |
| Move | North and West from the Entry Hall | Blocked by the outer wall | Pass |
| Move | South from the Old Armory | Blocked by solid rock | Pass |
| Pick up | In the Old Armory | Rusty Sword added, attack goes from 4 to 7 | Pass |
| Pick up | Same room a second time | "nothing here to pick up" | Pass |
| Combat menu | `x` | Rejected, asked again | Pass |
| Combat | Run from the Vault Rat | Player returns to the previous room, map shows `E` | Pass |
| Combat | Fight the Vault Rat, Drowned Guard and Vault Warden | Each enemy is defeated, damage matches attack values | Pass |
| Explore | Walk to The Sunken Vault and pick up the Vault Crown | Reached, item added to inventory | Pass |
| Quit | Quit to main menu, then Quit | Program ends normally | Pass |

## Run 2 - Player defeat

Fought all three enemies without picking up the sword.

| Expected | Result |
|---|---|
| Health reaches 0 during the Vault Warden fight | Pass |
| "Game over" message, then back to the main menu | Pass |
| A new game can be started afterwards | Pass |

## Run 3 - Input closes in the middle of a game

| Expected | Result |
|---|---|
| Program prints "Input was closed" and exits instead of looping forever | Pass |

## Run 4 - Potions, the item menu and winning

| Where | Input | Expected | Result |
|---|---|---|---|
| Use item | Chosen with nothing carried | "Your inventory is empty." | Pass |
| Use item | Rusty Sword | "already in your hand", nothing is used | Pass |
| Item menu | `abc` | "not a whole number", asked again | Pass |
| Item menu | `9` with 2 items carried | "not one of the choices", asked again | Pass |
| Item menu | `0` | Cancelled, nothing is used | Pass |
| Use item | Small Potion at 30/30 health | Potion is kept, "already at full health" | Pass |
| Use item | Small Potion at 28/30 health | Recovers 2 (stops at the maximum), potion is removed | Pass |
| Fight | Small Potion at 25/30 health | Recovers 5, potion is removed, the enemy still attacks | Pass |
| Fight | Use item, then `0` | No turn is spent, the enemy does not attack | Pass |
| Pick up | Vault Crown in The Sunken Vault | Victory message, back to the main menu | Pass |

## Run 5 - Menu numbers after adding Use item

| Input | Expected | Result |
|---|---|---|
| `6` in the game menu | Shows the map (6 used to be Quit) | Pass |
| `7` in the game menu | Quits to the main menu | Pass |

## Screenshots

Saved in `/images`.

**Successful compilation** (Rebuild, Debug | x64, 0 warnings, 0 errors)

![Build succeeded](../../images/milestone1-core-structure-build.png)

**Program running** (main menu, new game, first room)

![Program running](../../images/milestone1-core-structure-running.png)

**Input validation** (`abc` and `9` rejected, then moving and picking up an item)

![Input validation](../../images/milestone1-core-structure-input-validation.png)

**Combat and map** (fight with the Vault Rat, then View map)

![Combat and map](../../images/milestone1-core-structure-combat.png)
