# Level Guide - simple answers for viva

1.1 Map the City: Bridge has degree 3. Vault neighbours: Market, Bridge.
Adjacency list is best for traversal, matrix is best for checking one edge
in O(1), edge list is best for Kruskal.

1.2 Scout the Districts: BFS order = Vault, Market, Bridge, Park, Port,
Airfield. DFS order = Vault, Market, Park, Bridge, Port, Airfield.
Components = 1. Cycle = yes. BFS uses a queue, DFS uses a stack/recursion.

2.1 Fastest Escape: Dijkstra answer = 8.
Path = Vault, Market, Bridge, Park, Port, Airfield.
Dijkstra cannot take negative edges.

2.2 Toll Trap: Bellman-Ford answer = 3.
Path = Vault, Alley, Tunnel, Depot, Airfield. Negative edges are allowed.
A negative cycle is reported only if it is reachable from the source.

3.1 Build the Tunnel: Kruskal MST weight = 12, edges = 5.
3.2 Power the District: Prim MST weight = 12. Same total as Kruskal,
this is the proof both are correct.

4.1 Schedule the Heist: One valid order = Plan, Tools, Crew, Tunnel,
AlarmOff, Escape. If a directed cycle exists, no order is possible.

4.2 Crew Assignment: Bipartite = yes. Group 0 = A, B, C. Group 1 = D, E, F.
An odd cycle can never be bipartite.

5.1 Find the Weak Point: Bridge = C-D only. Articulation points = C and D.
Removing C-D breaks the graph into 2 pieces.

5.2 Escape Capacity: Max flow = 14. Source cut = 8 + 6 = 14.
So max flow = min cut, which proves the flow cannot be increased.
