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

Quit to main menu moved from `7` to `0` on 2026-12-06 when the game menu grew (see Run 9). This run was repeated with `0` and every row still passes.

## Run 6 - Final score

Added on 2026-12-06 with a new build (0 errors, 0 warnings). Each script was run 20 times.

| Run | Expected | Result |
|---|---|---|
| Win carrying only the Vault Crown | Vault Crown listed, Total: 200 gold | Pass (20 of 20) |
| Win after also picking up the Silver Coins | Both treasures listed, Total: 225 gold | Pass (20 of 20) |
| Defeat with no treasure | "No treasure carried.", Total: 0 gold | Pass (20 of 20) |

## Runs 7 to 14 - Choice and replay features

Added on 2026-12-06 with a new build (0 errors, 0 warnings). The fight scripts still send extra attack inputs, the same as the earlier runs.

## Run 7 - Backgrounds

| Input at "Choose a background" | Expected | Result |
|---|---|---|
| `1` (Diver) | View character shows 36/36 health, attack 4, empty inventory | Pass |
| `2` (Guard) | 30/30 health, attack 5 | Pass |
| `3` (Smuggler) | 30/30 health, attack 4, one Small Potion | Pass |

## Run 8 - Hidden stashes and traps

| Where | Input | Expected | Result |
|---|---|---|---|
| Old Armory | Pick up items without looking | Trap goes off, 3 damage, Rusty Sword is still picked up | Pass |
| Old Armory | Look around, then Pick up items | Trap is spotted and made safe, no damage | Pass |
| Old Armory | Look around again | "You search the room and find nothing hidden." | Pass |
| Collapsed Gallery | Look around | Gold Ring is found and listed | Pass |
| Collapsed Gallery | Pick up items | Gold Ring goes into the inventory | Pass |
| Smuggler's Cache | Pick up items with 6 health or less | Trap ends the run and the game over screen is shown | Pass |

## Run 9 - Journal and the new menu

| Where | Input | Expected | Result |
|---|---|---|---|
| Entry Hall | `7` | "0 of 4 pages found" and a hint to look for them | Pass |
| Dripping Corridor | Pick up items | Journal Page 1 goes into the journal, not the inventory | Pass |
| Dripping Corridor | `7` | Page 1 text, pages 2 to 4 "(not found yet)" | Pass |
| Dripping Corridor | `4` (Use item) | "Your inventory is empty." | Pass |
| Game menu | `8`, `-1`, `abc` | All three rejected and asked again | Pass |
| Game menu | `0`, then `2` | Quit prompt, No goes back to the game | Pass |
| Game menu | `0`, then `1` | Back to the main menu | Pass |

## Run 10 - Shrine blessing

| Where | Input | Expected | Result |
|---|---|---|---|
| Quiet Shrine | (arrive) | Menu shows "8. Pray at the shrine" and the prompt says (0-8) | Pass |
| Blessing prompt | `4` (Not yet) | Nothing changes, option 8 is still there | Pass |
| Blessing prompt | `3` (Show me the way) | Map shows every room, unvisited ones as `~`, enemies as `E` | Pass |
| Move menu after that | | Tide Gate and Bone Pit are named and marked "(enemy here)" | Pass |
| Game menu after a blessing | `8` | Rejected, the prompt says (0-7) again | Pass |
| Blessing prompt | `2` (Steady my arm) | Attack goes from 8 to 9 and View character agrees | Pass |
| Blessing prompt | `1` while hurt | Health is restored to full | Pass |
| Blessing prompt | `1` at full health | Refused, the blessing is kept for later | Pass |

## Run 11 - Smuggler's trade

| Who | Input | Expected | Result |
|---|---|---|---|
| Diver with Jade Idol (40) and Silver Coins (25) | Buy the Smuggler's Cutlass | Only the Jade Idol is offered as payment, cutlass received, idol gone | Pass |
| Diver | Buy the Strong Potion, then `0` at the treasure prompt | Cancelled, nothing changes | Pass |
| Diver | Buy the Strong Potion with the Silver Coins | Potion received, treasure carried drops to 0 gold | Pass |
| Diver | Buy the Small Potion with no treasure left | "You have no single treasure worth 15 gold or more." | Pass |
| Smuggler | Open the trade | Prices are 5, 15 and 30 instead of 15, 25 and 40 | Pass |
| Smuggler | Buy all three items | Ghost fades, option 8 leaves the menu, Look around says it has nothing left | Pass |

## Run 12 - Run summary, speed bonus and best score

Three wins in one session without closing the program.

| Run | Expected | Result |
|---|---|---|
| Shortest route, 6 moves | Treasure 200, speed bonus 57, total 257, "First finished run this session" | Pass |
| Same route with 2 extra moves | Speed bonus 51, total 251, "Best score this session: 257 gold." | Pass |
| Shortest route plus the Gold Ring | Total 272, "New best score this session! The old best was 257 gold." | Pass |
| Main menu after each run | Shows the best score so far | Pass |
| Defeat (20 runs) | No speed bonus line, treasure score only | Pass (20 of 20) |

## Run 13 - Full play-throughs

| Route | What was checked | Result |
|---|---|---|
| Shortest winning route as a Diver, 30 runs | Win, total 257 gold | Pass (30 of 30, lowest health at the vault 17) |
| Same route as a Guard, 30 runs | Win, total 257 gold | Pass (30 of 30, lowest health 16) |
| Same route as a Smuggler, 30 runs | Win, total 257 gold | Pass (30 of 30, lowest health 12) |
| Every room, every item, every enemy, shrine blessing, 30 runs | Treasure 310, speed bonus 27, total 337, 13 of 13 rooms, 3 of 3 enemies, 16 moves, 4 of 4 pages, "The journal is complete." | Pass (30 of 30) |

## Run 14 - Unexpected input on the new prompts

Every new prompt uses the same `Input::readInt` as the rest of the game. The inputs were letters, symbols, a blank line, a decimal, negative numbers, numbers outside the choices and a number too big for an `int`, several in a row.

| Prompt | Inputs | Expected | Result |
|---|---|---|---|
| Choose a background (1-3) | `abc`, `-1`, `0`, `4`, `!`, blank, `2.5`, `99999999999`, `@#$`, then `2` | 9 rejected with a message, then Guard is chosen | Pass |
| Choose a blessing (1-4) | `x`, `-3`, `5`, `@`, blank, `0`, then `4` | 6 rejected, then Not yet | Pass |
| Choose something to buy (0-3) | `?`, `-1`, `7`, blank, then `3` | 4 rejected, then the cutlass is chosen | Pass |
| Choose a treasure (0-1) | `abc`, `5`, `-2`, then `0` | 3 rejected, then cancelled | Pass |

No input caused a crash or a loop that would not end.
