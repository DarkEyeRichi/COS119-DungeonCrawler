# Milestone 4 - Testing Notes

**Builds tested:** Debug | x64, built on 2026-12-16 (Runs 1 to 4) and the final build on 2026-12-18 (Runs 5 to 12).
**Result:** both compiled with 0 errors and 0 warnings.

**How it was tested:** scripted play-throughs. The script reads each prompt and answers it, so a fight can take any number of turns. Every run used a folder with no score file in it unless the test says something else.

## Run 1 - Whole game on every setting (December 16)

Each run visits all 13 rooms, searches them, prays at the shrine and takes the crown. Every difficulty was played with every background, 12 runs each.

| Difficulty | Wins | Winning totals |
|---|---|---|
| Low Tide | 36 of 36 | 354 to 379 gold |
| Rising Tide | 34 of 36 | 361 to 386 gold |
| High Tide | 28 of 36 | 375 to 400 gold |

Every run ended in a win or a normal defeat and the program closed with exit code 0. Every win showed 13 of 13 rooms and 4 of 4 enemies.

## Run 2 - Top scores (#41)

| Test | Expected | Result |
|---|---|---|
| No score file | Empty board, no score line on the main menu, no crash. | Pass |
| First finished run | "New best score!" and the file is created with one line. | Pass |
| Close the game and start it again | The same score is on the main menu and under Top scores. | Pass |
| A name with `\|` in it | Saved and read back unchanged. | Pass |
| File with damaged lines: plain text, a blank line, `12abc`, a number too big for an int, a negative score, 0, an unknown result, missing parts | Every damaged line is skipped and the three good ones are kept, highest first. | Pass |
| File with 9 scores in the wrong order | Only the best 5, highest first. | Pass |
| A run below all 5 scores | "This run did not make the top scores." | Pass |
| File that cannot be written to | The player is told it could not be saved. The game keeps running and the file is not changed. | Pass |
| Defeat with no treasure | Not put on the board. | Pass |

## Run 3 - Use item (#42)

| Test | Expected | Result |
|---|---|---|
| Nothing but empty hands | Says there are no potions and does not ask for a number. | Pass |
| Carrying potion, sword, potion, treasure | Lists the 2 potions only. | Pass |
| Pick choice 2 from that list | The second potion is used. The sword and the treasure are still there. | Pass |
| Cancel | Back to the room menu. | Pass |

## Run 4 - Bad input on the changed menus

On December 16 the main menu had four choices. It has five in the final build, and Run 10 tests it again.

`5abc`, `abc5`, `3.5`, `-1`, `banana`, `!@#`, `99`, `2abc` and a blank line at each prompt.

| Prompt | Rejected | Result |
|---|---|---|
| Main menu (1-4) | 9 of 9 | Pass |
| Use item | 9 of 9 | Pass |

# Final test - December 18

Everything below was run on the final build. The older features were replayed, not only the new ones.

## Run 5 - Whole game after the enemies moved to unique_ptr (#44)

The same test as Run 1, repeated right after the change and before anything else was added. 12 runs with each background on each difficulty.

| Difficulty | Wins | Winning totals |
|---|---|---|
| Low Tide | 36 of 36 | 354 to 379 gold |
| Rising Tide | 36 of 36 | 361 to 386 gold |
| High Tide | 29 of 36 | 375 to 400 gold |

The totals are the same range as before the change. All 108 runs ended in a win or a normal defeat with exit code 0.

## Run 6 - Whole game on the final build

The full route visits all 13 rooms and finds all 4 journal pages. 10 runs with each background on each difficulty. Half of them kept the crown and half gave it back.

| Difficulty | Wins | Total when the crown is kept | Total when it is given back |
|---|---|---|---|
| Low Tide | 30 of 30 | 354 to 379 gold | 154 to 179 gold |
| Rising Tide | 30 of 30 | 361 to 386 gold | 161 to 186 gold |
| High Tide | 26 of 30 | 375 to 400 gold | 175 to 200 gold |

Giving the crown back always costs exactly 200 gold, which is what the crown is worth.

The short route goes straight to the crown and does not find all the journal pages, so no choice is offered at the crown. 10 runs on each difficulty as a Guard.

| Difficulty | Wins |
|---|---|
| Low Tide | 10 of 10 |
| Rising Tide | 10 of 10 |
| High Tide | 5 of 10 |

A defeat was also played on purpose on each difficulty by fighting everything as a Smuggler with no healing. Every defeat showed "Game over" and the ending Lost to the Vault, and went back to the main menu.

All 120 runs and the 3 defeats ended with exit code 0. Every win showed 13 of 13 rooms and 4 of 4 enemies on the full route.

## Run 7 - Endings (#43)

| Ending | How it was reached | Times seen in Run 6 | Result |
|---|---|---|---|
| The Thief Who Knew | All 4 pages, choice 1 at the crown | 42 | Pass |
| The Warden's Rest | All 4 pages, choice 2 at the crown | 44 | Pass |
| The Crown Taker | Crown taken with fewer than 4 pages. No choice is offered. | 25 | Pass |
| Lost to the Vault | Health reached 0 | 9 | Pass |

| Test | Expected | Result |
|---|---|---|
| Run summary | Shows `Ending:` with the right name every time. | Pass |
| Give the crown back | The crown is not in the final score list and the total is 200 lower. | Pass |
| Bad input at the crown choice (18 entries, including 0 and 3) | All rejected and asked again. | Pass |
| Top scores after a win | Says "made it out". | Pass |

## Run 8 - Save and Load (#6)

| Test | Expected | Result |
|---|---|---|
| No save file | Main menu says `Continue - no saved run yet`. Choosing it explains how to make a save. | Pass |
| Save and quit in the middle of a run | "Run saved", back to the main menu, and the menu shows the name, background and difficulty of the saved run. | Pass |
| Close the program, start it again, Continue | "Welcome back" and the room the player was in. | Pass |
| Compare before and after | View character, View map and Read journal print exactly the same text before saving and after loading. | Pass |
| Save again without doing anything | The new file is identical to the old one. | Pass |
| Move, then Quit without saving | The save file is not changed and can still be continued. | Pass |
| Keep playing | Back to the same room. | Pass |
| A name with `=` and `\|` in it | Saved and loaded unchanged. | Pass |
| Save file that cannot be written to | "The run could not be saved" and the player is still in the run. | Pass |

The hardest test: play the full route, and after every one of the 19 steps save, quit the program, start it again and continue.

| Difficulty | Restarts | Result | Rooms | Enemies | Moves | Total |
|---|---|---|---|---|---|---|
| Low Tide | 19 | Won, kept the crown | 13 of 13 | 4 of 4 | 18 | 359 gold |
| Rising Tide | 19 | Won, gave the crown back | 13 of 13 | 4 of 4 | 18 | 181 gold |
| High Tide | 19 | Won, gave the crown back | 13 of 13 | 4 of 4 | 18 | 195 gold |

The totals are inside the ranges from Run 6, so nothing was lost or picked up twice across a save. Beaten enemies stayed beaten, traps stayed safe, the shrine stayed used and the trader kept the same stock. After each of these wins the game said the save was removed, the file was gone, and the main menu said `Continue - no saved run yet`.

## Run 9 - Damaged save files (#6)

A real save file of 136 lines was damaged in different ways and then loaded with Continue. A file that still loaded was played for a few actions and then quit.

| How the file was damaged | Files | Refused with a message | Loaded and played | Crashes |
|---|---|---|---|---|
| Cut short after every line, including an empty file | 136 | 136 | 0 | 0 |
| Every line changed 11 ways: empty, letters, -1, 0, 2, a number too big for an int, a broken item, a made-up item, a room name, the line removed, the line doubled | 1,496 | 1,374 | 122 | 0 |
| Random characters written over 1 to 6 places | 150 | 147 | 3 | 0 |
| Not text at all, the wrong format number, the whole file written twice, an extra line at the end, an extra blank line at the end | 5 | 5 | 0 | 0 |
| **Total** | **1,787** | **1,662** | **125** | **0** |

The files that loaded were ones where the change was still a value the game allows, for example a different health number. Every one of the 1,787 runs ended with exit code 0. A refused file is never changed or deleted by the game.

This test found a bug. The first time it was run, a file with extra text after its last line was still loaded. `SaveFile::load` now checks that the end line is the last thing in the file, and the table above is from the run after that fix.

## Run 10 - Bad input on every prompt (#45)

16 entries at each prompt: `5abc`, `abc5`, `3.5`, `-1`, `banana`, `!@#`, `99`, `2abc`, a blank line, a line of spaces, `99999999999`, `2 3`, `0x3`, `1e0`, `+` and a line of 5,000 letters. An entry passes when it is rejected and the same prompt is asked again.

| Prompt | Rejected | Result |
|---|---|---|
| Main menu (1-5) | 16 of 16 | Pass |
| Background | 16 of 16 | Pass |
| Difficulty | 16 of 16 | Pass |
| Game menu | 16 of 16 | Pass |
| Move | 16 of 16 | Pass |
| Use item | 16 of 16 | Pass |
| Leave the vault | 16 of 16 | Pass |
| Fight | 16 of 16 | Pass |
| Shrine | 16 of 16 | Pass |
| Trade | 16 of 16 | Pass |
| Trade: which treasure to pay with | 16 of 16 | Pass |
| Crown choice (the same 16 plus `0` and `3`) | 18 of 18 | Pass |
| Name: blank, spaces, a tab, 21 letters, 5,000 letters | 5 of 5 | Pass |

Both runs were then played to a win, so none of the bad input left the game in a broken state. The crown choice was tested in a second run, because it is only offered to a player with all 4 journal pages.

## Run 11 - Every menu choice and the earlier bugs (#45)

| Test | Expected | Result |
|---|---|---|
| How to Play | Two screens, then back to the main menu. | Pass |
| Top scores with no file | "No scores yet." | Pass |
| Continue with no save | Explains how to make one. | Pass |
| Look around in an empty room | "find nothing hidden" | Pass |
| Pick up items in an empty room | "nothing here to pick up" | Pass |
| Use item with no potions | Says so and does not ask for a number. | Pass |
| View character, View map, Read journal | Each prints its screen. | Pass |
| Move north and west from the start | "outer wall" | Pass |
| Move into solid rock | "Solid rock blocks the way." | Pass |
| Stay here | Back to the game menu, and no move is counted. The save file still said `moves=0`. | Pass |
| Use item while carrying 2 potions, a sword and treasure | Lists the 2 potions only. | Pass |
| Walk into a guarded room | The fight starts. | Pass |
| Run from a fight | Back in the room the player came from. | Pass |
| Choice 8 in a room with no extra action | Rejected. | Pass |
| Quit without saving | Back to the main menu, no save file made. | Pass |
| Quit from the main menu | "Thanks for playing Sunken Vault!" and exit code 0. | Pass |
| Input closes at the main menu | "Input was closed." and exit code 0, no endless loop. | Pass |
| Input closes in the middle of a run | "Input was closed." and exit code 0, no endless loop. | Pass |

Bugs fixed earlier, checked again:

| Bug | When it was fixed | Still fixed |
|---|---|---|
| The player could walk into The Sunken Vault from the north and skip the Vault Warden. | Week 2 | Yes. South of the Lantern Room is solid rock, and the only way in is through the Tide Gate. |
| Use item listed things that cannot be used. | Week 4 | Yes. |
| A save file with extra text after its last line was loaded. | Week 4 | Yes, in Run 9. |

Rules from earlier weeks, checked again:

| Rule | Result |
|---|---|
| A number followed by letters, like `2abc`, is never read as the number. | Pass, at every prompt in Run 10. |
| Text at a number prompt is rejected and cannot trap the program in a loop. | Pass, at every prompt in Run 10. |
| A potion is not used up when the player is at full health. | Pass. The game says so and the potion is still in the inventory. |

## Run 12 - After removing the unused function (#47)

`Enemy::getTrait` was removed after the runs above, so the build was tested again. It compiled with 0 errors and 0 warnings.

| Test | Result |
|---|---|
| 12 full runs on each difficulty, 36 in all | 36 wins, all with exit code 0. |
| Enemy traits during those runs | Armor, healing bites, misses and critical hits all still showed up in the fights. |
| A defeat on each difficulty | "Game over" and the ending Lost to the Vault, exit code 0. |
| Save, close the program and continue after every step, on each difficulty | Won all three with 13 of 13 rooms, 4 of 4 enemies and 18 moves. |
| Bad input from Run 10 at every prompt but the crown choice | All rejected and asked again. |
| Every check from Run 11 | Pass. |

## What was not tested

- The game was only tested on Windows with the Debug | x64 build from Visual Studio.
- The save file was not tested on a full disk. A file that cannot be written was tested with a read-only file.
