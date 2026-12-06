# Vault Heist Deliverable 2 - Test Report

Tests run with `test_main.cpp`. No STL and no test library is used.
The test program prints PASS or FAIL for every test.

**Result: 50 passed, 0 failed** (full output in `TEST_OUTPUT.txt`)

## Tests by level

| Level | What is tested | Expected | Result |
|---|---|---|---|
| 1.1 | Vertex count | 6 | PASS |
| 1.1 | Edge count | 7 | PASS |
| 1.1 | Degree of Bridge | 3 | PASS |
| 1.1 | Matrix Vault-Market / Vault-Airfield | 1 / 0 | PASS |
| 1.2 | BFS order from Vault | Vault, Market, Bridge, Park, Port, Airfield | PASS |
| 1.2 | BFS traversal validity (parent is a real edge, no repeats) | valid | PASS |
| 1.2 | DFS order from Vault | Vault, Market, Park, Bridge, Port, Airfield | PASS |
| 1.2 | Connected components | 1 | PASS |
| 1.2 | Undirected cycle | yes | PASS |
| Edge | Components of a disconnected graph | 2 | PASS |
| Edge | A tree has no cycle | no cycle | PASS |
| Edge | BFS on a single vertex graph | 1 visit | PASS |
| 2.1 | Dijkstra distance to Airfield | 8 | PASS |
| 2.1 | Dijkstra distance to Bridge | 3 | PASS |
| 2.1 | Dijkstra path check (path weight = distance) | valid | PASS |
| 2.1 | Heat capacity = ceil(1.5 x 8) + 2 | 14 | PASS |
| 2.1 | Dijkstra rejects a negative edge | rejected | PASS |
| 2.2 | Bellman-Ford distance to Airfield | 3 | PASS |
| 2.2 | Bellman-Ford path check | valid | PASS |
| 2.2 | Reachable negative cycle | detected | PASS |
| 2.2 | Unreachable negative cycle | not reported | PASS |
| 3.1 | Kruskal total weight | 12 | PASS |
| 3.1 | Kruskal edge count | V-1 = 5 | PASS |
| 3.1 | Kruskal MST check (connected, no cycle) | valid | PASS |
| 3.2 | Prim total weight | 12 | PASS |
| 3.2 | Prim MST check | valid | PASS |
| 3.2 | Kruskal total = Prim total | 12 = 12 | PASS |
| 4.1 | Topo order size | 6 | PASS |
| 4.1 | Topo order check (every edge goes forward) | valid | PASS |
| 4.1 | Directed cycle | reported, no order | PASS |
| 4.2 | Level graph is bipartite | yes | PASS |
| 4.2 | Colouring check (no edge inside one group) | valid | PASS |
| 4.2 | Odd cycle | not bipartite | PASS |
| 5.1 | Bridge count | 1 | PASS |
| 5.1 | The bridge | C-D | PASS |
| 5.1 | Articulation points | 2 (C and D) | PASS |
| 5.1 | Bridge check by removal and recounting components | valid | PASS |
| 5.1 | Simple cycle has no bridge and no articulation point | 0 / 0 | PASS |
| 5.2 | Max flow | 14 | PASS |
| 5.2 | Capacity check | valid | PASS |
| 5.2 | Max flow = min cut (source cut 8 + 6) | 14 = 14 | PASS |

## Validation checks used

- Traversal: no vertex is visited twice, every parent link is a real edge
- Shortest path: the path is rebuilt from parents and its weight is added again; it must equal the reported distance
- MST: V-1 edges, connected, no cycle, total weight matches
- Topological order: for every directed edge u -> v, u comes before v
- Bipartite: no edge joins two vertices of the same colour
- Bridges: the edge is removed and components are counted again; the count must increase
- Max flow: flow never crosses source or sink capacity, and the value equals the min cut in the level graph
