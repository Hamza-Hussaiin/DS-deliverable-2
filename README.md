# Vault Heist: The Escape Network
## Deliverable 2 - Graph Algorithms

A separate, standalone game. It continues the Vault Heist story of Deliverable 1,
but it does not need any Deliverable 1 file to run.
Deliverable 1 was about trees. Deliverable 2 is about graphs.

The thief is out of the vault. Districts are vertices, streets are edges.
Cross the city and reach the Airfield through 10 missions in 5 acts.

## Before you run - one step only

Copy `font.ttf` from the `assets` folder of your Deliverable 1 project into
the `assets` folder of this project. The `assets` folder also holds the menu
background picture (`menu_bg.jpg`) and the sound effects (`click.wav`,
`step.wav`, `win.wav`, `fail.wav`); keep them next to `font.ttf`. You already use the same SFML as
Deliverable 1, so nothing else needs to be installed or changed.

## Build and run the game (Windows)

Your SFML is **SFML-2.6.1-windows-vc17-64-bit**, saved in your Downloads
folder. vc17 means it is for the Microsoft compiler, so use the MSVC build:

```
build_tests.bat
build_msvc.bat
VaultHeist2.exe
```

Run `build_msvc.bat` from the Developer Command Prompt for VS, or from
the VS Code terminal after loading the VS developer environment.
Its SFML address is already set to
`D:\Downloads\SFML-2.6.1-windows-vc17-64-bit\SFML-2.6.1`, so you do not
need to change anything. This is the inner folder, the one that directly
contains the `include`, `lib` and `bin` folders. Do not use SFML 3.0.2: its event API is
different and this code uses the SFML 2 API, same as Deliverable 1.

After building, copy all the dll files from the `bin` folder of
SFML-2.6.1 next to `VaultHeist2.exe` (same as you did in Deliverable 1).

## Build and run the tests (no SFML needed)

From the Developer Command Prompt for VS:

```
build_tests_msvc.bat
```

The same tests can also be built with g++ where it is installed:

```
g++ -std=c++17 -Wall -Wextra Graph.cpp GraphAlgorithms.cpp Validator.cpp LevelManager.cpp test_main.cpp -o run_tests.exe
run_tests.exe
```

Result on this code: 50 passed, 0 failed. Full output is in `TEST_OUTPUT.txt`
and the checklist is in `TEST_REPORT.md`.

## Controls

- Mouse click: select menu buttons, levels, districts and game buttons
- Step: show the next state of the algorithm
- Run: show the final state at once
- Restart: start the level again
- Check Result: opens the result screen once all steps are shown. If pressed
  early, the state panel tells you to finish the steps first
- Hint: shows a short hint for the level, press again to hide it
- Click a district in a level: the state panel shows its degree and neighbours
- F11: switch between full screen and window. The window can also be resized
  or maximised; the game keeps its shape and clicks stay exact at any size

Levels unlock one by one. Finish a level to unlock the next one.

## The 10 missions

| Level | Mission | Concept |
|---|---|---|
| 1.1 | Map the City | Adjacency list, matrix, edge list |
| 1.2 | Scout the Districts | BFS, DFS, components, cycle detection |
| 2.1 | Fastest Escape | Dijkstra |
| 2.2 | Toll Trap | Bellman-Ford, negative cycle check |
| 3.1 | Build the Tunnel | Kruskal + Union-Find |
| 3.2 | Power the District | Prim |
| 4.1 | Schedule the Heist | Topological sort (Kahn) |
| 4.2 | Crew Assignment | Bipartite check (BFS two-colouring) |
| 5.1 | Find the Weak Point | Bridges and articulation points |
| 5.2 | Escape Capacity | Edmonds-Karp max flow |

## Project structure

| File | Work |
|---|---|
| `Containers.h` | Own data structures: dynarray, intqueue, intstack, minheap, unionfind |
| `Graph.h / Graph.cpp` | Vertex, edge, adjacency list, matrix and edge list text |
| `GraphAlgorithms.h / .cpp` | All 10 algorithms, separate from the GUI |
| `Validator.h / .cpp` | Checks results independently of the GUI |
| `LevelManager.h / .cpp` | The 10 fixed level graphs, missions and answers |
| `Renderer.h / .cpp` | Draws the graph, buttons and text (SFML) |
| `StatePanel.h / .cpp` | Shows queue / distance table / MST edges / colours / flow |
| `ScoreManager.h` | Heat, mistakes, stars, time (ctime + ceil) |
| `Controller.h` | Step / Run control over algorithm states |
| `Game.h / .cpp` | Menu, campaign map, level screen, result screen |
| `main.cpp` | Starts the game |
| `test_main.cpp` | 50 tests for all algorithms and edge cases |

## Rules followed in this code

- No STL at all: no vector, list, map, stack, queue, algorithm, thread or chrono
- Only these headers are used: iostream, string, cmath, cstdlib, ctime, and SFML
- All data structures are made by hand with classes and arrays
- No global variables and no enums
- All variable names are lowercase
- Very few comments, only short and important ones
