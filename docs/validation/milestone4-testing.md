# Milestone 4 - Testing Notes

**Build tested:** Debug | x64, built on 2026-12-16.
**Result:** compiled with 0 errors and 0 warnings.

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

`5abc`, `abc5`, `3.5`, `-1`, `banana`, `!@#`, `99`, `2abc` and a blank line at each prompt.

| Prompt | Rejected | Result |
|---|---|---|
| Main menu (1-4) | 9 of 9 | Pass |
| Use item | 9 of 9 | Pass |
