# Milestone 2 - Testing Notes

**Build tested:** Debug | x64, built with MSBuild on 2026-12-02.
**Result:** compiled with 0 errors and 0 compiler warnings.

**How it was tested:** scripted play-throughs, the same way as Milestone 1. Each one fed a prepared list of answers into the program, one line per prompt, and the output was checked against what was expected.

Damage is random now, so a fight no longer takes a fixed number of turns. The fight scripts send more attack inputs than a fight can need, paired with an input that is harmless once the fight is over, and each script was run many times.

## Run 1 - The Vault Warden can no longer be skipped

| Where | Input | Expected | Result |
|---|---|---|---|
| Lantern Room | Move South (the old shortcut) | "Solid rock blocks the way." | Pass |
| Quiet Shrine | Move East | "Solid rock blocks the way." | Pass |
| Quiet Shrine | Pick up items | Small Potion is still there | Pass |
| Tide Gate | Run from the Vault Warden | Player returns to the Quiet Shrine | Pass |
| Tide Gate | Beat the Vault Warden, then move East | The Sunken Vault is reached | Pass |
| The Sunken Vault | Move North | "Solid rock blocks the way." | Pass |
| The Sunken Vault | Pick up the Vault Crown | Victory message, back to the main menu | Pass |

## Run 2 - Random damage

The fight with the Vault Rat was run 40 times without the sword.

| What was checked | Expected | Result |
|---|---|---|
| Player hits (attack 4) | Only 3, 4 or 5, and all three show up | Pass (36, 31 and 27 times) |
| Vault Rat hits (attack 2) | Only 1, 2 or 3, and all three show up | Pass (16, 21 and 17 times) |
| Player health after the fight | Not the same every time | Pass (25 to 29 out of 30) |
| Every run | Fight is won and the program exits normally | Pass (40 of 40) |

## Run 3 - Move menu shows each direction

| Where | Expected in the Move menu | Result |
|---|---|---|
| Entry Hall, new game | North and West "blocked (outer wall)", South and East "unexplored" | Pass |
| Entry Hall | Choosing North still gives the outer wall message | Pass |
| Dripping Corridor | East "blocked (solid rock)", West "Entry Hall", South "unexplored" | Pass |
| Dripping Corridor | Choosing East still gives the solid rock message | Pass |
| Dripping Corridor, after running from the Vault Rat | South "Guard Post (enemy here)" | Pass |

## Run 4 - The game can still be won

Full play-through run 30 times: pick up the Rusty Sword, beat the Vault Rat, go through the Quiet Shrine, beat the Vault Warden and pick up the Vault Crown.

| What was checked | Expected | Result |
|---|---|---|
| Player hits with the sword (attack 7) | Only 6, 7 or 8 | Pass |
| Vault Warden hits (attack 5) | Only 4, 5 or 6 | Pass |
| Every run | Victory message, then the program exits normally | Pass (30 of 30) |

## Run 5 - Quit confirmation

| Where | Input | Expected | Result |
|---|---|---|---|
| Game menu | `7` | "Quit to the main menu?" with Yes and No | Pass |
| Confirm prompt | `abc` | "not a whole number", asked again | Pass |
| Confirm prompt | `3` | "not one of the choices", asked again | Pass |
| Confirm prompt | `2` (No) | Back in the game, still in the Entry Hall | Pass |
| Game menu | `7`, then `1` (Yes) | Back to the main menu | Pass |

## Run 6 - Final score

Added on 2026-12-06 with a new build (0 errors, 0 warnings). Each script was run 20 times.

| Run | Expected | Result |
|---|---|---|
| Win carrying only the Vault Crown | Vault Crown listed, Total: 200 gold | Pass (20 of 20) |
| Win after also picking up the Silver Coins | Both treasures listed, Total: 225 gold | Pass (20 of 20) |
| Defeat with no treasure | "No treasure carried.", Total: 0 gold | Pass (20 of 20) |
