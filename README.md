# The Last Train - Programming Fundamentals Project (Procedural / No Structs)

CS-1002: Programming Fundamentals (AI & DS)
Roll No: 26i-0092, 26i-0062

THE LAST TRAIN is a deterministic text-based rescue game in C++. The player moves through a 5-floor building (20 rooms), rescues an injured passenger and a stranded cat, finds the clue digits 4, 2, 7 to open the cabinet for the Train Key, repairs Lift 2, and boards the train at F5-R2 before Energy or Time runs out.

## Architecture Overview
This project strictly follows primitive procedural programming concepts:
- **No Structs / No OOP**: All variables, game statuses, inventory, and building rooms are stored in primitive types (`int`, `char`, `bool`) and multi-dimensional parallel arrays.
- **No dynamic memory**: only fixed-size arrays are used, and every array index is checked before use, so the program cannot leak memory.
- `include/`: Modular C++ header definitions (`config.h`, `state.h`, `level.h`, `simulator.h`, `physics.h`, `switches.h`, `logger.h`, `util.h`, `viewer_iface.h`).
- `src/core/`: Modular implementation files.
- `data/`: Building map (`building.txt`), configuration (`initial-state.txt`) and test inputs (`test_win.txt`, `test_random.txt`).
- `out/`: Runtime save states (`savegame.txt`) and session summary reports (`game_summary.txt`).
- `docs/`: Blueprint diagrams (`Project_Diagram.jpg`) and documentation.

| File | Job |
|---|---|
| `level.cpp` | Reads `building.txt` (doors, windows, walls, items) and `initial-state.txt` |
| `physics.cpp` | Room connections, Energy/Time changes, inventory |
| `switches.cpp` | Lift 1, Lift 2, locked door, fuse, cabinet code |
| `simulator.cpp` | Menu, game loop, move / inspect / collect / use / unlock / board |
| `logger.cpp` | `savegame.txt` save and load, `game_summary.txt` report |
| `viewer_iface_core.cpp` | Dashboard, room details, map, objectives checklist |
| `util.cpp` | Clamping, trimming, string compare, headers |

## Build Instructions (g++ C++17)
Open a terminal in the project folder (the folder that has `data`, `include`, `src`, `out`).

```bash
g++ -std=c++17 -Wall -Wextra -Iinclude src/core/*.cpp -o last_train
```

The program builds with no warnings.

## Run Instructions
Always run the program from the project folder, because it uses the relative paths `data/building.txt`, `data/initial-state.txt` and `out/`.

Windows (Command Prompt):
```
last_train
```

Linux / macOS:
```bash
./last_train
```

Step by step:
1. Choose `1` for a new game (or `2` to load `out/savegame.txt`).
2. Enter a starting floor (1-5) and room (1-4).
3. Use the numbered menu: 1 Move, 2 Inspect, 3 Collect, 4 Use, 5 Unlock cabinet, 6 Board train, 7 Map, 8 Objectives, 9 Save, 10 Load, 11 Help, 0 Quit.
4. After every successful action (move, inspect, collect, use, unlock, board, load) the updated building map is printed. It shows `[P]` in your room and only the items that are still in each room.
5. The game ends when you board the train at F5-R2, or when Energy or Time reaches 0.
6. At the end, the report is written to `out/game_summary.txt`. Choosing Quit also saves the game to `out/savegame.txt`.

Tip: starting in F4-R2 makes a full 520 / 520 victory possible.

## Verifying Deterministic Output
The game has no random numbers and no clock, so the same inputs always give the same result.

1. The file `data/test_win.txt` has the menu inputs for one complete game (start in F4-R2, full 520 / 520 victory), one input per line.
2. Run the game twice with the same file and save both outputs.

Windows (Command Prompt):
```
last_train < data\test_win.txt > run1.txt
copy out\game_summary.txt summary1.txt
last_train < data\test_win.txt > run2.txt
copy out\game_summary.txt summary2.txt
fc run1.txt run2.txt
fc summary1.txt summary2.txt
```

Linux / macOS:
```bash
./last_train < data/test_win.txt > run1.txt
cp out/game_summary.txt summary1.txt
./last_train < data/test_win.txt > run2.txt
cp out/game_summary.txt summary2.txt
diff run1.txt run2.txt
diff summary1.txt summary2.txt
```

3. `fc` should say "no differences encountered" and `diff` should print nothing. This shows the moves, Energy, Time, score and summary are identical in both runs.

## Output Files
The sample files in `out/` come from one complete game played with random inputs (`data/test_random.txt`). It ends when Time reaches 0. To make them again: `last_train < data\test_random.txt` (Windows) or `./last_train < data/test_random.txt` (Linux / macOS).

- `out/savegame.txt`: player room, Energy, Time, score, emergency trips, inventory, objectives, and the items left in every room.
- `out/game_summary.txt`: result, final score, remaining Energy and Time, objectives checklist with points, and session audit.
