# Vault Heist: The Escape Network
## Deliverable 2 - Graph Algorithms

A separate, standalone game. It continues the Vault Heist story of Deliverable 1,
but it does not need any Deliverable 1 file to run.
Deliverable 1 was about trees. Deliverable 2 is about graphs.

The thief is out of the vault. Districts are vertices, streets are edges.
Cross the city and reach the Airfield through 10 missions in 5 acts.

## Before you run - one step only

Copy `font.ttf` from the `assets` folder of your Deliverable 1 project into
the `assets` folder of this project. You already use the same SFML as
Deliverable 1, so nothing else needs to be installed or changed.

## Build and run the game (Windows, g++)

```
build_tests.bat
build_game.bat
VaultHeist2.exe
```

`build_game.bat` expects SFML in `C:\SFML`. If your SFML is in another
folder, open `build_game.bat` and change only the first line (`SFML_DIR`).

After running the game, copy these SFML files next to `VaultHeist2.exe`
(same as you did in Deliverable 1):
`sfml-graphics-2.dll`, `sfml-window-2.dll`, `sfml-system-2.dll`,
`sfml-audio-2.dll`, `sfml-network-2.dll`, `openal32.dll`

## Build and run the tests (no SFML needed)

```
g++ -std=c++17 -Wall -Wextra Graph.cpp GraphAlgorithms.cpp Validator.cpp LevelManager.cpp test_main.cpp -o run_tests.exe
run_tests.exe
```

Result on this code: 48 passed, 0 failed. Full output is in `TEST_OUTPUT.txt`
and the checklist is in `TEST_REPORT.md`.

## Controls

- Mouse click: select menu buttons, levels, districts and game buttons
- Step: show the next state of the algorithm
- Run: show the final state at once
- Restart: start the level again
- Check Result: available after the last step, opens the result screen
- Click a district in a level: the state panel shows its degree and neighbours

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
| `test_main.cpp` | 48 tests for all algorithms and edge cases |

## Rules followed in this code

- No STL at all: no vector, list, map, stack, queue, algorithm, thread or chrono
- Only these headers are used: iostream, string, cmath, cstdlib, ctime, and SFML
- All data structures are made by hand with classes and arrays
- No global variables and no enums
- All variable names are lowercase
- Very few comments, only short and important ones
