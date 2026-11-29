# Milestone 1 - Testing Notes

**Build tested:** Debug | x64, Visual Studio 2022 toolset (v143), built with MSBuild on 2026-11-29.
**Result:** compiled with 0 errors and 0 compiler warnings.

**How it was tested:** three scripted play-throughs. Each one fed a prepared list of answers into the program, one line per prompt, and the output was checked against what was expected.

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

## Still to add

- Screenshots of the build and the running program in `/images` (suggested name: `milestone1-core-structure`).
