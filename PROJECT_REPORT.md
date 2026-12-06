# Project Report - Vault Heist: The Escape Network
## Deliverable 2: Graph Algorithms

### 1. Introduction

Vault Heist: The Escape Network is the second deliverable of the Vault Heist
game. Deliverable 1 covered trees inside the vault. Deliverable 2 is a
separate, standalone game about the escape after the vault. The thief starts
at the Vault District and must reach the Airfield. The city is a graph:
districts are vertices and streets are edges. Edge weights are travel costs,
directed edges are one-way streets, and capacities are the maximum flow a
route can carry.

The game has 10 missions in 5 acts. In every mission the player presses Step
or Run and watches the algorithm work. The graph changes colour and the state
panel shows the working of the algorithm, for example the queue in BFS, the
distance table in Dijkstra, or the selected edges in Kruskal. A level is
complete only when the result also passes the independent validator. Every
mission has a Hint button with a short hint, in the style of Deliverable 1.
The menu and campaign screens use a background picture of the vault and the
escape network, and small sound effects play on clicks, steps and results.
The window can be resized or maximised, and F11 switches to full screen; the
game area keeps its 1100x650 shape at any size, so clicks stay exact.

### 2. Architecture

The project is divided into small modules so that the algorithm logic never
depends on the graphics.

- Graph stores vertices, edges and the adjacency list. It also produces the
  adjacency matrix text and the edge list text.
- GraphAlgorithms implements all required algorithms. Each function takes a
  graph, fills a list of steps, and returns a result. It knows nothing about
  SFML.
- LevelManager holds the 10 fixed level graphs, the mission text and the
  expected answer of every level.
- Renderer draws vertices, edges, labels, highlights and buttons with SFML.
- StatePanel shows the step text and the algorithm state: distances, MST
  edges, colours, bridges or flow values, plus heat and mistakes.
- ScoreManager keeps heat, mistakes, stars and time.
- Controller moves forward through the recorded steps (Step and Run).
- Validator checks results again in its own way, separately from the GUI.
- Game connects everything: main menu, campaign map, level screen and
  result screen.

Flow of one level: LevelManager gives the graph, GraphAlgorithms runs and
returns steps and a result, Validator checks the result, Controller steps
through the states, Renderer and StatePanel show them, and ScoreManager
gives stars at the end.

### 3. Graph representation

A vertex is { id, label, x, y } and an edge is
{ id, from, to, weight, capacity, directed }. IDs are fixed integers.
The main representation is the adjacency list: for every vertex, an array of
the edge numbers that start from it. For an undirected edge, the edge number
is stored in the list of both endpoints, so traversal can go both ways. For
a directed edge it is stored only at the start vertex, so direction is kept.

Three representations are compared in Level 1.1. The adjacency list is best
for traversal because all neighbours of a vertex are found directly, in
O(V + E) for a full traversal. The adjacency matrix answers "is there an
edge from u to v?" in O(1), but it always takes O(V x V) space. The edge
list is the simplest to store and is the natural input for Kruskal, which
must sort all edges.

All data structures are made by hand, as required. The project uses no STL.
Containers.h contains a dynamic array, a queue, a stack, a binary min-heap
and Union-Find, all built on plain arrays. The only headers used are
iostream, string, cmath, cstdlib, ctime and SFML.

### 4. Algorithms

**BFS (Level 1.2)** uses the hand-made queue. Vertices are visited layer by
layer, so in an unweighted graph BFS also gives the path with the fewest
edges. The same file uses DFS (recursion with parent tracking) for depth
first order, connected components and cycle detection in an undirected
graph. Time: O(V + E).

**Dijkstra (Level 2.1)** uses the min-heap. It repeatedly takes the
unsettled vertex with the smallest tentative distance and relaxes its
edges. It is correct only because all weights are non-negative, so the code
first checks the graph and refuses to run if a negative edge exists.
Time: O((V + E) log V).

**Bellman-Ford (Level 2.2)** relaxes all edges V-1 times, so negative
edges are allowed. One extra pass checks for a negative cycle. A cycle is
reported only when it is reachable from the source, because unreachable
vertices keep infinite distance and are never relaxed. Time: O(VE).

**Kruskal (Level 3.1)** sorts the edge list by weight with a simple sort
(the graphs are small) and accepts an edge only when Union-Find says its
endpoints are in different groups, which stops cycles. **Prim (Level 3.2)**
grows one tree from the start vertex with the min-heap, always adding the
cheapest edge leaving the tree. Both give total weight 12 on the level
graph, which is also used as a cross-check. Time: Kruskal O(E log E),
Prim O(E log V). An MST needs a connected undirected graph; with V-1
edges, connected and acyclic, the validator accepts the result.

**Topological sort (Level 4.1)** is Kahn's algorithm: vertices with
indegree zero go into the queue and are removed one by one. If fewer than
V vertices come out, a directed cycle exists and no order is possible.
Time: O(V + E).

**Bipartite check (Level 4.2)** is BFS two-colouring. Every neighbour must
get the opposite colour. If an edge ever joins two vertices of the same
colour, the graph is not bipartite; an odd cycle always causes this.
Time: O(V + E).

**Bridges and articulation points (Level 5.1)** use one DFS that records
discovery time and low-link values. An edge u-v is a bridge when
low[v] > disc[u]. A non-root vertex u is an articulation point when a
child v has low[v] >= disc[u]; the root is one when it has more than one
DFS child. These rules are for undirected graphs. Time: O(V + E).

**Edmonds-Karp (Level 5.2)** repeats one idea: find an augmenting path in
the residual graph with BFS, push the bottleneck flow, and update forward
and reverse residual edges. Reverse edges are important because they let a
later path cancel a bad earlier choice. It stops when BFS cannot reach
the sink. In the level graph the max flow is 14, equal to the source cut
capacity 8 + 6, which shows the max-flow min-cut equality. Time: O(VE^2).

### 5. Game design

The screens are: main menu, campaign map with 5 acts and 10 levels, the
level screen, and the result screen with stars and the reference answer.
Levels unlock one by one. Colours are not the only signal: the current
vertex is gold, visited vertices are teal, the selected district is blue,
group colours in the bipartite level are blue and orange, and every state
is also written in words in the state panel.

Heat is a small game mechanic, not complexity. For the Dijkstra route
level, heat capacity = ceil(1.5 x optimal path cost) + 2, using ceil from
cmath. Heat rises by the cost of each road at the moment Dijkstra locks
that road into the route, so a full run ends at heat 8 against the
capacity of 14, and Step and Run give the same heat. For the Bellman-Ford
level, heat is kept separate from the algorithm weights, because changing
a negative weight would break the algorithm. In the other levels heat
rises by 2 for each mistake. Stars depend on correctness and mistakes:
3 stars with no mistake, 2 with one mistake, 1 for a valid finish with
more mistakes, 0 for an invalid result.

### 6. Testing

Every algorithm was tested before the GUI was connected, with small graphs
whose answers were worked out by hand. The test program (test_main.cpp)
contains 50 tests and all 50 pass. Examples: BFS order
Vault, Market, Bridge, Park, Port, Airfield; Dijkstra distance 8;
Bellman-Ford distance 3 with a reachable negative cycle detected and an
unreachable one ignored; Kruskal and Prim both 12; a directed cycle makes
topological sort fail; an odd cycle is not bipartite; the weak-point graph
has exactly one bridge (C-D) and two articulation points (C and D); max
flow is 14. Edge cases include a disconnected graph, a single vertex,
a tree with no cycle, and a negative edge offered to Dijkstra.

Validation is also separate: the validator rebuilds a shortest path and
adds its weights again, checks that an MST has V-1 edges and no cycle,
checks every edge of a topological order, removes each reported bridge
and counts components again, and compares max flow with cut capacity.

Execution evidence: for each level, the Step button shows the initial
graph, the intermediate states and the final state, and the result screen
shows the verified answer. Screenshots of these three stages per level
go in the screenshots folder of the submission.

### 7. Limitations

The level graphs are fixed and small by design, so the simple sort in
Kruskal and the fixed-size arrays (maximum 16 vertices and 40 edges per
graph) are enough, but they would not suit very large graphs. There is no
free graph editor, no zoom or pan, and progress is kept only for the
current session. Prim and Kruskal report a spanning forest situation only
through the edge count flag; the campaign graphs are all connected, so
this case appears only in tests.

### 8. Conclusion

Deliverable 2 turns ten graph algorithms into ten playable missions. The
algorithms are independent of the interface, every result is validated,
and the player sees not only the final answer but also how the algorithm
reached it, step by step.
