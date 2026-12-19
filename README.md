# Project & Portfolio 1

### Richard Luna

Hello my name is Richard Luna. I am a student from Full Sail. The purpose of this repository is to practice development using version control. This work will help me begin to build a portfolio of skills and accomplishment that can be shared in the future.

<br>

## 🎮 &nbsp; Sunken Vault

Sunken Vault is my project for this course. It is a text-based dungeon crawler written in C++ as a Visual Studio Console Application. You explore a flooded vault one room at a time, fight four kinds of enemies, trade with a ghost, collect the pages of an old journal and try to reach the Vault Crown at the bottom. A run can be saved and continued later, and the five best scores are kept between sessions.

To build and run it:

1. Open dev/SunkenVault/SunkenVault.sln in Visual Studio 2022.
2. Choose Debug and x64 at the top of the window.
3. Press Ctrl+F5 to build the game and start it.

Every choice in the game is made by typing the number next to it and pressing Enter. How to Play on the main menu explains the rest.

The code is in the dev folder, the documentation for each milestone is in the docs folder, and the screenshots are in the images folder. The final version is described in docs/Milestone4.md.

![The main menu and the start of a run](images/final-run.png)

<br>

## 📢 &nbsp; Weekly Stand Up

Each week I will summarize my milestone activity and progress by writing a stand-up. A stand-up is meant to be a succinct update on how things are going. Use these prompts as a guide on what to write about:

⚙️ Overview - What I worked on this past week
<br>
🌵 Challenges - What problems did I have & how I'm addressing them
<br>
🏆 Accomplishments - What is something I "leveled up" on this week
<br>
🔮 Next Steps - What I plan to prioritize and do next

<br>

### Week 1

⚙️ **Overview**

I set up the repository, the dev branch and my GitHub Project board, and built the foundation of Sunken Vault, my text-based dungeon crawler. It has its own classes for the player, enemies, items, rooms, the dungeon and the game. The map is a 4 x 4 grid stored as a 2D vector of rooms. The player can move around, pick up items, drink potions, fight three enemies in turn-based combat and win by picking up the Vault Crown.

🌵 **Challenges**

The hardest part was deciding who owns the enemies. The dungeon creates each one with the new keyword and a room only points at it, so I had to delete them in the destructor and turn off copying the dungeon so the same enemy could not be deleted twice. I also found a bug at the end of the week: the Sunken Vault could be entered from the Quiet Shrine without fighting the Vault Warden. I wrote it down as a known issue to fix first in Week 2.

🏆 **Accomplishments**

I leveled up on input validation. Every prompt reads the whole line and converts it inside try/catch, so letters, symbols and blank lines are rejected with a message and the program never gets stuck in a loop. I do not use cin.clear() or cin.ignore() anywhere.

🔮 **Next Steps**

Fix the Vault Warden bug, add random damage so fights are not all the same, and make the Move menu show which directions are open.

### Week 2

⚙️ **Overview**

I fixed the bug that let the player skip the Vault Warden, added random damage to combat, and made the Move menu show what is in each direction. After that I added a confirmation before quitting and a final score. In the second half of the week I added features that give the player choices: three backgrounds to pick from at the start, hidden stashes and traps that Look around can find, journal pages that tell the story of the vault, a one-time blessing at the Quiet Shrine, a ghost that trades goods for treasure, and a run summary with a speed bonus and a best score for the session.

🌵 **Challenges**

Random damage broke my test scripts. They feed a fixed list of inputs into the game, and a fight no longer takes a fixed number of turns. I fixed it by sending extra attack inputs paired with an input that does nothing once the fight is over, and running each script 20 to 40 times. The other challenge was Game.cpp getting too big as I added features. I moved the journal and the trader into their own classes so Game only runs the menus for them.

🏆 **Accomplishments**

I leveled up on testing code that has random results, and on deciding which class should own new data. I also wrote a small Random helper on top of std::mt19937 and learned how a const version of a function lets a menu look at a room without being able to change it.

🔮 **Next Steps**

Add more enemy types that behave differently, then critical hits and misses and enemies that drop items. Save and Load comes last so the save file only has to be designed once.

### Week 3

⚙️ **Overview**

I worked on combat and on cleaning up the code. Each enemy now has a trait that changes how it fights: the Vault Rat is hard to hit, the Drowned Guard has armor, a new Bloated Leech heals when it bites, and the Vault Warden hits harder when it is hurt. Attacks can miss or land as a critical hit for double damage, and a beaten enemy can drop an item. Before adding any of that I moved the fight out of Game and into its own Combat class. On the last day I added a difficulty choice at New Game. Low Tide makes every enemy weaker, High Tide makes every enemy stronger, and a fast win pays more on a harder setting.

🔧 **Improvements**

Most of the work was refactoring. Game.cpp was 864 lines and held the fights, the Use item menu and the whole trading conversation. Fights are now in Combat, Use item is in InventoryMenu and trading is in TradeMenu. I split playGame, movePlayer and showScore into smaller functions, so the longest function in Game went from 104 lines to 46. The win and the defeat used to repeat the same code and now both call finishRun. Every menu prompt goes through one new function, Input::readChoice, that builds the text "(1-5)" from the same range it checks. Input validation now tells the player what was wrong: 2abc is repeated back with how many of its characters could be read as a number.

🌵 **Challenges**

Moving the fight into Combat meant it could no longer reach the Use item menu, because that was a private function of Game. I gave that menu its own file that both can use. Testing was harder too. An attack can miss now, so a fight has no fixed length and a single run proves nothing. I ran the full route 100 times and counted the messages to check that the misses, critical hits and drops matched the chances in the code. I also had to make sure the game could still be won, so I ran the shortest route 60 times with each background. The Smuggler wins 54 of 60 when only attacking and 59 of 60 when healing first.

🏆 **Accomplishments**

I leveled up on refactoring without changing what the program does. I moved one thing at a time, rebuilt, and replayed the same scripts before the next change, so a mistake could only be in the last thing I touched. I also learned to return a small struct from a function (AttackRoll) and to use an enum class for a result so the code reads FightResult::PlayerRan and not false.

🔮 **Next Steps**

Before Week 4 I plan to design the save file and start Save and Load with File I/O, so a run and the best score are not lost when the program closes. I also want to keep the name of the Vault Crown in one place, because the win check and the dungeon both type it. After that it is a last round of testing and cleanup for the final milestone.

### Week 4

🔎 **Overview**

This week I finished Sunken Vault. I added Save and Load, so a run can be saved from the quit menu and continued from the main menu, even after the game has been closed. The five best scores are kept in a file too. A player who finds all four journal pages now gets a choice at the crown, and each choice has its own ending. I also fixed the Use item menu so it only lists potions.

🧹 **Project Wrap-Up**

Before submitting I cleaned up how the dungeon holds its enemies. It used to create them with new and delete them in its destructor. Now they are in a vector of unique_ptr, so they are deleted on their own and the destructor is gone. Each class writes and reads its own part of the save file, so Game does not need to know what is inside a Player or a Room. I split How to Play into two screens so it no longer scrolls off the console, and the name of the Vault Crown is in one place. Then I replayed the whole game and not only the new parts: every menu choice, bad input on every prompt, a win and a defeat on all three difficulties, and the bugs I fixed in earlier weeks.

🧟 **Challenges**

The hardest part was loading. A Player cannot be created without a name and a background, and a Dungeon cannot be built without a difficulty, so those three had to go at the top of the save file and be read before anything else. The other problem was a damaged save file. I did not want a file that someone edited by hand to crash the game, so every line is checked and the load stops at the first line that is wrong. I tested that by cutting the file short at every line and by changing every line, more than 1,700 files in all. None of them crashed the game, and that testing found one mistake: a file with extra text after its last line was still accepted, so I fixed that.

🏆 **Biggest Takeaway**

The most valuable thing I learned was how to stay organized with GitHub. I barely used it before this course, because most of my games were made on Roblox. Writing an Issue before the code, moving it across the board and merging through a pull request made me finish one thing at a time, and I always knew what was left. I want to use it the same way on a project with a team.

🔮 **Future Development**

I would add more than one save slot and let the player save in the middle of a run without leaving it. After that I would add a second floor with new rooms and enemies, and more endings, for example for a player who avoids every fight they can. I would also like to read the map from a file, so a new dungeon could be made without changing the code.
