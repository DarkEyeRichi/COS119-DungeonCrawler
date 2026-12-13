# Milestone 3 - Testing Notes

**Build tested:** Debug | x64, built with MSBuild on 2026-12-12.
**Result:** compiled with 0 errors and 0 compiler warnings.

**How it was tested:** scripted play-throughs, the same way as Milestones 1 and 2. Each one fed a prepared list of answers into the program, one line per prompt, and the output was checked against what was expected.

Fights are more random than they were in Milestone 2. An attack can miss, so a fight has no fixed length. The fight scripts send more attack inputs than a fight can need, paired with an input that is harmless once the fight is over, and each script was run many times. For the combat rules I counted the fight messages over 100 runs and compared them with the chances in the code.

## Run 1 - Each kind of input at one prompt

Main menu, which allows 1 to 3.

| Input | Expected | Result |
|---|---|---|
| `5abc` | Rejected. Message says only the first 1 of its 4 characters was a number. | Pass |
| `abc5` | Rejected as not a whole number. | Pass |
| `3.5` | Rejected. Message says only the first 1 of its 3 characters was a number. Must not be read as 3 (Quit). | Pass |
| `-1` | Rejected as not one of the choices. | Pass |
| `banana` | Rejected as not a whole number. | Pass |
| `2abc` | Rejected. Must not be read as 2 (How to Play). | Pass |
| `!@#` | Rejected as not a whole number. | Pass |
| blank line, and a line of only spaces | "Nothing was typed." | Pass |
| `99` | Rejected as not one of the choices. | Pass |
| `99999999999` | Rejected as not one of the choices. No crash. | Pass |
| a line of 5,000 digits | Rejected as not one of the choices. No crash. | Pass |
| `2 3` | Rejected. | Pass |
| `0x3`, `1e0`, `+3x` | Rejected. | Pass |
| 50 letters in a row | Rejected, and only the first 20 are repeated back, followed by "...". | Pass |
| `2` | Accepted. | Pass |
| ` 2 ` with spaces or tabs around it | Accepted as 2. | Pass |
| `+2`, `03` | Accepted as 2 and 3. They are whole numbers in the range. | Pass |

## Run 2 - The same nine bad entries at every prompt

One script played a full winning run and, at each prompt, first sent these nine entries: `5abc`, `abc5`, `3.5`, `-1`, `banana`, `!@#`, `99`, `2abc` and a blank line. It was run 5 times. A second script did the same at the two trade menus.

| Prompt | Bad entries rejected | Result |
|---|---|---|
| Main menu (1-3) | 9 of 9 | Pass |
| Background (1-3) | 9 of 9 | Pass |
| Difficulty (1-3), added December 13 | 9 of 9 | Pass |
| Game menu (0-7) | 9 of 9 | Pass |
| Game menu, typing 8 in a room with no room action | Rejected | Pass |
| Game menu, typing 8 at the shrine after it was used | Rejected | Pass |
| Move menu (1-5) | 9 of 9 | Pass |
| Use item menu (0-1) | 9 of 9 | Pass |
| Fight menu (1-3) | 9 of 9, and the fight carried on from the same turn | Pass |
| Shrine menu (1-4) | 9 of 9 | Pass |
| Quit confirmation (1-2) | 9 of 9 | Pass |
| Trade, what to buy (0-3) | 9 of 9 | Pass |
| Trade, which treasure to pay with (0-1) | 9 of 9 | Pass |
| Name prompt, blank | "Please type at least one character." | Pass |
| Name prompt, 30 characters | "That is 30 characters long. Please use 20 or fewer." | Pass |
| Every run | Ended in a win and exited normally. No crash and no loop. | Pass (5 of 5) |

`3.5` at the fight menu matters most. If it were read as 3 the player would run from the fight. It was rejected every time.

## Run 3 - Combat still works after moving it to the Combat class

Run before any new combat rule was added, to check the refactor on its own.

| What was checked | Expected | Result |
|---|---|---|
| Shortest winning route, 35 runs | Same fight menu and messages as Milestone 2, and a win every time | Pass (35 of 35) |
| Run from a fight | Player goes back to the room they came from | Pass |
| Use item in a fight, then Cancel | The turn is not used | Pass |

## Run 4 - Enemy traits

The route that visits every room and fights all four enemies, run 100 times as the Guard with the Rusty Sword (attack 8, so a normal hit rolls 7, 8 or 9).

| Enemy | What was checked | Expected | Result |
|---|---|---|---|
| Every enemy | The fight starts with a line that explains the trait | Shown before the first turn | Pass |
| Every enemy | Enemy health on the fight screen | Shown out of its maximum and never above it | Pass |
| Vault Rat (Quick) | How often the player missed | About 30 percent | Pass (68 of 195 attacks, 35 percent) |
| Drowned Guard (Armored) | Damage of a normal hit | Only 6, 7 or 8 | Pass (73, 65 and 58 times) |
| Drowned Guard (Armored) | "Its armor blocks 1." | On every hit against the guard and never on another enemy | Pass (222 of 222, and 0 on the others) |
| Bloated Leech (Draining) | Healing after it hits | Recovers 2 health, never above 10 | Pass (85 times, highest health seen was 10) |
| Vault Warden (Enraged) | Normal hits before it is at half health | Only 4, 5 or 6 | Pass (22, 34 and 28 times) |
| Vault Warden (Enraged) | Normal hits after the roar message | Only 6, 7 or 8 | Pass (28, 28 and 22 times) |
| Vault Warden (Enraged) | The roar message | At most once in a fight | Pass (85 fights had it once, 15 ended before it) |

## Run 5 - Misses and critical hits

Counted from the same 100 runs.

| What was checked | Chance in the code | Result |
|---|---|---|
| Player misses against the three enemies that are not quick | 10 percent | Pass (67 of 746 attacks, 9.0 percent) |
| Player hits that were critical | 15 percent | Pass (124 of 806 hits, 15.4 percent) |
| Enemy attacks that missed | 10 percent | Pass (47 of 542 attacks, 8.7 percent) |
| Enemy hits that were critical | 10 percent | Pass (51 of 495 hits, 10.3 percent) |
| Player critical hit damage | Only 14, 16 or 18, which is 7, 8 or 9 doubled | Pass |
| Player critical hit on the Drowned Guard | Only 13, 15 or 17, the doubled roll less 1 for armor | Pass |
| Enemy critical hit damage | Always double a normal roll: rat 2, 4, 6. Leech 4, 6, 8. Guard 6, 8, 10. Warden 8, 10, 12, or 12, 14, 16 when enraged | Pass |
| A miss | No damage, and a leech that misses does not heal | Pass |
| A miss against the rat and against the others | "darts aside" for the rat, "You swing ... and miss" for the others | Pass |

## Run 6 - Enemy drops

| What was checked | Expected | Result |
|---|---|---|
| Vault Warden | Always drops the Warden's Seal (30 gold) | Pass (99 of 99 wins) |
| Bloated Leech | Always drops a Strong Potion | Pass (100 of 100) |
| Drowned Guard | Always drops a Small Potion | Pass (100 of 100) |
| Vault Rat | Tarnished Coin about half the time | Pass (48 of 99) |
| Drowned Guard | Guard's Signet about half the time | Pass (48 of 99) |
| Drop message | "The ... leaves something behind:" with the items listed | Pass |
| Pick up items after a fight | Takes the drop along with anything else on the floor | Pass |
| Pick up items when nothing dropped | "There is nothing here to pick up." | Pass |
| Running from a fight | Nothing is dropped | Pass |
| Final score | Counts dropped treasure. The four totals seen were 367, 372, 387 and 392 gold | Pass (23, 28, 28 and 20 times) |

## Run 7 - Full play-throughs

| Route | Runs | Result |
|---|---|---|
| Every room, every item, all four enemies (Guard) | 100 | 99 wins, 1 defeat at the Vault Warden. Every win showed 13 of 13 rooms, 4 of 4 enemies, 4 of 4 pages and 16 moves. |
| Shortest route, Diver, Attack only | 60 | 59 wins |
| Shortest route, Guard, Attack only | 60 | 57 wins |
| Shortest route, Smuggler, Attack only | 60 | 54 wins |
| Shortest route, Smuggler, shrine heal and a potion before the Vault Warden | 60 | 59 wins |
| Trade route (Smuggler buys the cutlass and a Strong Potion) | 40 | Every trade gave the right item for the right treasure. 33 wins. This script fights the Drowned Guard and never heals. |

Every run exited normally, win or lose.

## Run 8 - Defeat

A route with no sword and no healing, run 30 times.

| What was checked | Expected | Result |
|---|---|---|
| Health reaches 0 in a fight | "You have fallen in the Sunken Vault. Game over." | Pass (27 of 30 runs ended this way) |
| Score after a defeat | Treasure only, no speed bonus line | Pass |
| Run summary after a defeat | Rooms, enemies, moves and pages shown | Pass |
| After pressing Enter | Back to the main menu | Pass |

## Run 9 - The refactored menus behave the same as before

| What was checked | Expected | Result |
|---|---|---|
| How to Play | Lists the new combat rules, then returns to the main menu | Pass |
| Two runs in one session | "First finished run", then "New best score", and the best score on the main menu | Pass (272 then 307 gold, 3 of 3 sessions) |
| Move into the outer wall and into solid rock | The same messages as Milestone 2, and no move is counted | Pass |
| Pick up the Rusty Sword without looking | The trap goes off for 3 damage | Pass |
| Quit to main menu, then No | Back in the game | Pass |
| Quit to main menu, then Yes | Main menu | Pass |
| Trade, then Leave with goods still for sale | The trade choice stays in the game menu | Pass |
| Trade when no treasure is worth enough | The ghost refuses and the offers are shown again | Pass |
| Shrine, Not yet | The shrine can still be used later | Pass |
| Input closed in the middle of a run | "Input was closed. Exiting Sunken Vault." and a normal exit | Pass |

## Run 10 - Difficulty (added December 13)

Built again in Debug x64 after the change: 0 errors and 0 compiler warnings.

The every-room route from Run 7 (Guard, 16 moves), 100 runs on each setting.

| Setting | Wins | Enemy health shown in the fights (rat, leech, guard, warden) | Speed bonus line | Totals on a win |
|---|---|---|---|---|
| Low Tide | 100 of 100 | 5, 7, 11, 19 | 18 gold (2 for every move under 25) | 358, 363, 378, 383 |
| Rising Tide | 99 of 100 | 8, 10, 14, 22 | 27 gold (3 for every move under 25) | 367, 372, 387, 392 |
| High Tide | 76 of 100 | 12, 14, 18, 26 | 45 gold (5 for every move under 25) | 385, 390, 405, 410 |

| What was checked | Expected | Result |
|---|---|---|
| Rising Tide | The same enemy numbers, the same damage and the same four totals as Run 5 to Run 7 | Pass |
| Enemy normal hits on Low Tide | Rat 1 or 2. Leech 1 to 3. Guard 2 to 4. Warden 3 to 5, or 5 to 7 when enraged | Pass |
| Enemy normal hits on High Tide | Rat 2 to 4. Leech 3 to 5. Guard 4 to 6. Warden 5 to 7, or 7 to 9 when enraged | Pass |
| Enemy critical hits on High Tide | Always double a normal roll, up to 18 for the enraged Warden | Pass |
| Every win, on every setting | The run summary shows 4 of 4 enemies beaten | Pass |
| The difficulty menu | Lists the three settings with their numbers and the speed bonus | Pass |
| Nine bad entries at the difficulty prompt | All rejected, then `2` is accepted | Pass (5 of 5 runs, each one a win) |
| Run summary | Shows the name of the difficulty after a win and after a defeat | Pass |
| Two runs in one session, Low Tide then High Tide | Each run uses its own setting, and the best score is kept between them | Pass (a 378 gold win, then a High Tide defeat with 115 gold, best score still 378) |
| How to Play | Has a line that explains the difficulty | Pass |

High Tide with each background, on a 12 move route that beats all four enemies and prays at the shrine. The script never drinks a potion. 60 runs each.

| Background | Wins on High Tide |
|---|---|
| Diver | 53 of 60 |
| Guard | 41 of 60 |
| Smuggler | 35 of 60 |

High Tide can be lost by a player who only attacks, which is the point of it. Every run exited normally, win or lose.

## Known limits

- `+2` and `03` are accepted as 2 and 3.
- The best score is still lost when the program closes. Save and Load is Issue #6.
