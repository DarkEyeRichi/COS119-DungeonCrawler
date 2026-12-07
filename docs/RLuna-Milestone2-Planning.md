> Use this worksheet to plan the next phase of your project **before you begin coding**
> Be clear, specific, and intentional—this will guide your development this week.

---
## 📌 Project Overview

**Project Name:**  
→ Sunken Vault (COS119 Dungeon Crawler)

**What does your program currently do? (1–3 sentences)**  
→ Sunken Vault is a text-based dungeon crawler that runs in the console. The player explores a 4 x 4 map one room at a time, picks up items, fights enemies in turn-based combat, and wins by getting past the Vault Warden and picking up the Vault Crown. Every choice is made from a numbered menu, and bad input is rejected instead of crashing the program.

---
## 🔍 Current Progress Check

**What is working right now?**  
→ From Milestone 1:

- Main menu, How to Play, and the game menu (Move, Look around, Pick up items, Use item, View character, View map, Quit to main menu)
- A 4 x 4 map stored as a 2D vector of rooms, with solid rock cells and a text map
- Items: a weapon that raises attack, potions that heal, and treasure
- Turn-based combat against three enemies with Attack, Use item and Run
- Winning by picking up the Vault Crown, and losing when health reaches 0
- Input validation on every prompt

Built this week and merged into `main`:

- The Vault Warden bug fix
- Random damage in combat
- The Move menu that shows each direction
- Quit confirmation
- The final score

Added later in the week: backgrounds, hidden stashes and traps, journal pages, the shrine blessing, the smuggler's trade and the run summary. They are described in `docs/RLuna_Milestone2.md`.

**What is NOT working or incomplete?**  
→ At the start of this week the biggest problem was a bug. The player could walk into the Sunken Vault from the Quiet Shrine and win without fighting the Vault Warden. That was the first thing I fixed. What is still incomplete:

- All three enemies fight the same way. Only their health and attack numbers are different.
- There is no Save and Load. Closing the program loses the run.
- I do not have Milestone 2 build and run screenshots yet.

**What feels confusing or messy in your code?**  
→ Four things:

- `Game.cpp` is my biggest file at about 450 lines. It holds the menus, movement, item use, combat and the score. Combat could move into its own class later.
- The map is typed in by hand in `Dungeon::buildLayout` using row and column numbers. It is hard to picture the map from the code, which made the Vault Warden bug easy to miss.
- `Item` has one `value` number that means something different for each type: health for a potion, attack for a weapon, gold for treasure.
- The win check in `Game` looks for an item by the name "Vault Crown". If I rename the item in `Dungeon.cpp`, the game can no longer be won.

---
## 🚀 Feature Planning

List the features you plan to add or improve this week.

### Feature 1
**Name:**  
→ Random damage in combat (Issue #12)

**What does this feature do?**  
→ Every hit by the player or an enemy does the attack power give or take 1, and never less than 1. With the Rusty Sword my attack is 7, so I hit for 6, 7 or 8. The numbers come from a small `Random` helper built on `std::mt19937`.

**Why is this feature important?**  
→ In Milestone 1 every fight played out exactly the same way, so there was no risk and no reason to play again. Random numbers are what make each run of a dungeon crawler different. The `Random` helper is also needed for features I want later, like critical hits and item drops.  
Status: built, tested and merged into `main`.

---
### Feature 2
**Name:**  
→ Move menu that shows what is in each direction (Issue #13)

**What does this feature do?**  
→ Next to North, South, East and West the menu shows the room name if I have been there, "unexplored" if I have not, or why the way is blocked (outer wall or solid rock). A visited room that still has an enemy in it is marked "(enemy here)".

**Why is this feature important?**  
→ Before this the player had to pick a direction to find out it was a wall. The player should know what a choice means before making it. It also helps after running from a fight, because the menu shows where the enemy is.  
Status: built, tested and merged into `main`.

---

### Feature 3 (optional)
**Name:**  
→ Final score when the run ends (Issue #16)

**What does this feature do?**  
→ After a win or a defeat the game lists each treasure the player is carrying and adds it up in gold. Winning with only the Vault Crown is 200 gold. Picking up the Silver Coins on the way makes it 225.

**Why is this feature important?**  
→ The game ended with a message and nothing to compare one run to another. A score gives the player a reason to explore the rooms that are not on the shortest path.  
Status: built, tested and merged into `main`.

---
## 🧩 System Design Updates

**Will you need to create any new classes? If so, which ones?**  
→ One new helper, `Random`, in its own `Random.h` and `Random.cpp`. It is a namespace with one function, `Random::range(min, max)`, set up the same way as my `Input` helpers. It does not need to be a class because there is no data to keep in an object. There are no other new classes this week. Later, more enemy types will need classes that inherit from `Enemy`, and Save and Load will get its own class.

**Will you modify any existing classes? How?**  
→ Three of them:

- `Game`: new functions `rollDamage`, `describeExit`, `confirmQuit` and `showScore`. `fight` uses `rollDamage` for both sides, and the Move menu uses `describeExit`.
- `Dungeon`: the layout changes to fix the Vault Warden bug. The Quiet Shrine moves one cell west and the cell above the vault becomes solid rock. A read-only `getRoom` is added so the Move menu can look at a room without being able to change it.
- `Player`: new `getTreasureValue` that adds up the treasure in the inventory.

`Enemy`, `Item`, `Room` and `Input` do not change.

**What data structures will you use (vectors, 2D vectors, etc.)?**  
→ The ones I already have. This week's features do not need new ones.

- A 2D vector, `std::vector<std::vector<Room>>`, for the map. The Move menu reads the cells next to the player by row and column.
- `std::vector<Item>` for the player's inventory and for the items on a room's floor. The score loops over the inventory.
- `std::vector<Enemy*>` in `Dungeon` to keep track of every enemy it created so it can delete them.
- `enum class ItemType` to tell potions, weapons and treasure apart.

---
## 🔄 Program Flow

**Describe how a user interacts with your program:**

1. Program starts → The title and the main menu are shown: New Game, How to Play, Quit.
2. User chooses → New Game, types a name, and then picks from the game menu by typing a number: Move, Look around, Pick up items, Use item, View character, View map or Quit to main menu.
3. Program responds → Move shows what is in each direction, moves the player and describes the new room. If an enemy is there a fight starts with Attack, Use item or Run, and each hit does random damage. Anything that is not a valid choice gets a message and the same prompt again.
4. Loop/next step → The game menu repeats until the player picks up the Vault Crown, runs out of health, or confirms Quit. A win or a defeat shows the final score. Then the main menu comes back and repeats until the user picks Quit.

---
## 🎯 Usability Improvements

How will you make your program easier to use this week?

- Clearer prompts:  
→ The Move menu says what is in each direction instead of only listing North, South, East and West. Fight messages show the damage of every hit. How to Play explains random damage, the Move menu and the score.

- Better error handling:  
→ Every new prompt goes through `Input::readInt`, so letters, blank lines and numbers that are not a choice are rejected and asked again. The Move menu checks the edge of the map before it looks at a room, so it can never read outside the grid. A hit can never roll less than 1 damage.

- Improved menu/navigation:  
→ Quit to main menu asks Yes or No first, and No goes back to the game with nothing changed. Blocked directions are labeled so the player does not waste a turn on a wall. A room with an enemy the player ran from is marked "(enemy here)".

---
## ⚠️ Potential Challenges

**What do you think will be the hardest part this week?**  
→ Testing. My Milestone 1 tests feed a fixed list of inputs into the game. With random damage a fight does not take a fixed number of turns, so the same list can end a fight early and send the leftover inputs to the wrong menu. My plan is to send more attack inputs than any fight can need, each paired with an input that does nothing outside a fight, and to run every script 20 to 40 times. The second hardest part is changing the map to fix the bug without making the game impossible to win, so I will replay the whole route to the crown after the change.

**What is your plan if you get stuck?**  
→ In this order:

1. Use the Visual Studio debugger. Set a breakpoint, step through the code and watch the variables.
2. Test the smallest piece by itself before testing the whole game.
3. Look it up on cppreference or Microsoft Learn.
4. Go back to the course material, then ask in the class Discord or go to office hours.
5. Commit working code before starting each feature, so I can always go back to a version that works.

---

## 📈 Level Up Goal

**What skill are you focusing on improving this week?**  
→ Pointers and who owns the memory. My `Dungeon` creates every `Enemy` with `new` and each `Room` only points at one. I had to turn off copying the `Dungeon` so the same enemy cannot be deleted twice. I understand why it works, but I want to be more confident with it before I add more enemy types.

**What will you do to improve it?**  
(e.g., tutorial, practice, debugging, office hours)  
→ Go back over the pointer material from class. Put a breakpoint in the `Dungeon` destructor and step through each `delete` in the Visual Studio debugger. Write a small practice project that creates and deletes objects with `new` and `delete`. Ask in Discord whether a smart pointer would be a better fit here.

---
## 🗓️ Task Breakdown (GitHub Issues Planning)

List the tasks you plan to create as GitHub Issues:

All of these are created as GitHub Issues and are on my Project board. A checked box means the work is done.

- [x] #11 Sunken Vault can be reached without fighting the Vault Warden (bug)
- [x] #12 Add random damage to combat
- [x] #13 Show which directions are open in the Move menu
- [x] #14 Ask for confirmation before quitting to the main menu
- [x] #16 Show a final score when the run ends
- [x] #17 Write the Week 1 and Week 2 stand-ups in the README
- [ ] #18 Add Milestone 2 build and run screenshots
- [x] #24 Let the player pick a background at New Game
- [x] #25 Make Look around search the room for hidden stashes and traps
- [x] #26 Add journal pages and a Read journal option
- [x] #27 Add a one-time blessing at the Quiet Shrine
- [x] #28 Add a ghost trader that swaps treasure for goods
- [x] #29 Show a run summary and keep the best score
- [x] #30 Test unexpected input on every new prompt
- [ ] #15 Add more enemy types (next milestone)

---

## 🔥 Final Check

Before you start coding, ask yourself:

- [x] Do I know what I’m building this week?
- [x] Do I know where to start?
- [x] Did I break my work into small tasks?

If yes → start coding 🚀  
If no → refine your plan first

---
## 😈 Final Thought

> Plan it now… or debug it later.

---
## Additional Planning Notes

These are my notes from the other planning steps for this milestone.

### Inspiration

I looked at older text and dungeon games to see what they do that my game did not do yet.

| Game | What I noticed | What I took from it |
|---|---|---|
| Colossal Cave Adventure | The player gets points for the treasure they bring back, which gives a reason to explore every room. | Final score (Issue #16) |
| Zork | Treasure is worth points, and SAVE and RESTORE mean a long run is not lost. | Final score, and Save and Load later (Issue #6) |
| Rogue | Every run is different because of random numbers, and there are many kinds of monsters. | Random damage (Issue #12), more enemy types (Issue #15) |
| Hunt the Wumpus | The game warns the player about the rooms next to them before they move. | Move menu that shows each direction (Issue #13) |
| NetHack | Attacks can miss, and monsters leave items behind when they are beaten. | Critical hits and misses (Issue #19), enemy drops (Issue #20) |

### Feature order

1. Fix the Vault Warden bug. I cannot trust any test of the ending while the last fight can be skipped.
2. `Random` helper, then random damage. The helper comes first because later features need it too.
3. Move menu. It only reads the map, so it is safe to add once the map is fixed.
4. Quit confirmation. Small, and it reuses the input validation I already have.
5. Final score. Needs the win and game over paths to be working.
6. Later: more enemy types, critical hits and misses, enemy drops, and Save and Load last so I only design the save file once.

I build one feature, test it, and commit it before starting the next one.

### How the classes communicate

- `Game` creates one `Player` and one `Dungeon` for each run and passes them by reference to its own functions.
- `Game` asks `Dungeon` for a room with `getRoom(row, col)`. It always checks `Dungeon::isInside` first.
- A `Room` does not own its enemy. It keeps a pointer, and `Game` passes that enemy by reference to `fight`.
- In a fight, `Game` gets the attack power from the `Player` or `Enemy`, sends it to `rollDamage`, which calls `Random::range`, and then calls `takeDamage` on the other one.
- Only `Game` asks the user for input, and it always goes through `Input`.

### References

- Colossal Cave Adventure: https://en.wikipedia.org/wiki/Colossal_Cave_Adventure
- Zork: https://en.wikipedia.org/wiki/Zork
- Rogue: https://en.wikipedia.org/wiki/Rogue_(video_game)
- Hunt the Wumpus: https://en.wikipedia.org/wiki/Hunt_the_Wumpus
- NetHack: https://en.wikipedia.org/wiki/NetHack
- `std::uniform_int_distribution`: https://en.cppreference.com/w/cpp/numeric/random/uniform_int_distribution
- Random number library in Visual C++: https://learn.microsoft.com/en-us/cpp/standard-library/random
