#include "LevelManager.h"

LevelManager::LevelManager()
{
    levelcount = 0;
}

Graph LevelManager::makecitygraph()
{
    Graph graph;
    graph.addvertex(0, "Vault", 90, 260);
    graph.addvertex(1, "Market", 230, 130);
    graph.addvertex(2, "Bridge", 230, 390);
    graph.addvertex(3, "Park", 380, 260);
    graph.addvertex(4, "Port", 520, 390);
    graph.addvertex(5, "Airfield", 560, 130);
    graph.addedge(0, 1, 1, 0, false);
    graph.addedge(0, 2, 1, 0, false);
    graph.addedge(1, 3, 1, 0, false);
    graph.addedge(2, 3, 1, 0, false);
    graph.addedge(2, 4, 1, 0, false);
    graph.addedge(3, 5, 1, 0, false);
    graph.addedge(4, 5, 1, 0, false);
    graph.buildadjacency();
    return graph;
}

Graph LevelManager::makeweightedgraph()
{
    Graph graph;
    graph.addvertex(0, "Vault", 90, 260);
    graph.addvertex(1, "Market", 230, 130);
    graph.addvertex(2, "Bridge", 230, 390);
    graph.addvertex(3, "Park", 380, 260);
    graph.addvertex(4, "Port", 520, 390);
    graph.addvertex(5, "Airfield", 560, 130);
    graph.addedge(0, 1, 2, 0, false);
    graph.addedge(0, 2, 5, 0, false);
    graph.addedge(1, 2, 1, 0, false);
    graph.addedge(1, 3, 4, 0, false);
    graph.addedge(2, 3, 2, 0, false);
    graph.addedge(2, 4, 6, 0, false);
    graph.addedge(3, 4, 1, 0, false);
    graph.addedge(3, 5, 5, 0, false);
    graph.addedge(4, 5, 2, 0, false);
    graph.buildadjacency();
    return graph;
}

Graph LevelManager::makedirectedgraph()
{
    Graph graph;
    graph.addvertex(0, "Vault", 90, 260);
    graph.addvertex(1, "Alley", 230, 130);
    graph.addvertex(2, "Tunnel", 330, 300);
    graph.addvertex(3, "Depot", 460, 180);
    graph.addvertex(4, "Airfield", 580, 300);
    graph.addedge(0, 1, 1, 0, true);
    graph.addedge(0, 2, 4, 0, true);
    graph.addedge(1, 2, -2, 0, true);
    graph.addedge(1, 3, 2, 0, true);
    graph.addedge(2, 3, 3, 0, true);
    graph.addedge(3, 4, 1, 0, true);
    graph.addedge(2, 4, 5, 0, true);
    graph.buildadjacency();
    return graph;
}

Graph LevelManager::makemstgraph()
{
    Graph graph;
    graph.addvertex(0, "A", 90, 260);
    graph.addvertex(1, "B", 230, 130);
    graph.addvertex(2, "C", 230, 390);
    graph.addvertex(3, "D", 380, 260);
    graph.addvertex(4, "E", 520, 390);
    graph.addvertex(5, "F", 560, 130);
    graph.addedge(0, 1, 4, 0, false);
    graph.addedge(0, 2, 2, 0, false);
    graph.addedge(1, 2, 1, 0, false);
    graph.addedge(1, 3, 5, 0, false);
    graph.addedge(2, 3, 8, 0, false);
    graph.addedge(2, 4, 3, 0, false);
    graph.addedge(3, 4, 2, 0, false);
    graph.addedge(3, 5, 6, 0, false);
    graph.addedge(4, 5, 4, 0, false);
    graph.addedge(1, 4, 7, 0, false);
    graph.buildadjacency();
    return graph;
}

Graph LevelManager::makedaggraph()
{
    Graph graph;
    graph.addvertex(0, "Plan", 90, 260);
    graph.addvertex(1, "Tools", 230, 130);
    graph.addvertex(2, "Crew", 230, 390);
    graph.addvertex(3, "Tunnel", 380, 260);
    graph.addvertex(4, "Alarm", 520, 390);
    graph.addvertex(5, "Escape", 560, 130);
    graph.addedge(0, 1, 1, 0, true);
    graph.addedge(0, 2, 1, 0, true);
    graph.addedge(1, 3, 1, 0, true);
    graph.addedge(2, 3, 1, 0, true);
    graph.addedge(3, 4, 1, 0, true);
    graph.addedge(4, 5, 1, 0, true);
    graph.addedge(2, 4, 1, 0, true);
    graph.buildadjacency();
    return graph;
}

Graph LevelManager::makebipartitegraph()
{
    Graph graph;
    graph.addvertex(0, "A", 110, 130);
    graph.addvertex(1, "D", 300, 90);
    graph.addvertex(2, "B", 110, 270);
    graph.addvertex(3, "E", 300, 250);
    graph.addvertex(4, "C", 110, 410);
    graph.addvertex(5, "F", 300, 410);
    graph.addedge(0, 1, 1, 0, false);
    graph.addedge(0, 3, 1, 0, false);
    graph.addedge(2, 1, 1, 0, false);
    graph.addedge(2, 5, 1, 0, false);
    graph.addedge(4, 3, 1, 0, false);
    graph.addedge(4, 5, 1, 0, false);
    graph.buildadjacency();
    return graph;
}

Graph LevelManager::makeweakgraph()
{
    Graph graph;
    graph.addvertex(0, "A", 90, 180);
    graph.addvertex(1, "B", 220, 90);
    graph.addvertex(2, "C", 220, 280);
    graph.addvertex(3, "D", 380, 180);
    graph.addvertex(4, "E", 520, 90);
    graph.addvertex(5, "F", 520, 280);
    graph.addedge(0, 1, 1, 0, false);
    graph.addedge(1, 2, 1, 0, false);
    graph.addedge(2, 0, 1, 0, false);
    graph.addedge(2, 3, 1, 0, false);
    graph.addedge(3, 4, 1, 0, false);
    graph.addedge(4, 5, 1, 0, false);
    graph.addedge(5, 3, 1, 0, false);
    graph.buildadjacency();
    return graph;
}

Graph LevelManager::makeflowgraph()
{
    Graph graph;
    graph.addvertex(0, "Vault", 90, 260);
    graph.addvertex(1, "North", 240, 120);
    graph.addvertex(2, "South", 240, 400);
    graph.addvertex(3, "East", 420, 120);
    graph.addvertex(4, "West", 420, 400);
    graph.addvertex(5, "Airfield", 580, 260);
    graph.addedge(0, 1, 0, 8, true);
    graph.addedge(0, 2, 0, 6, true);
    graph.addedge(1, 3, 0, 6, true);
    graph.addedge(1, 4, 0, 4, true);
    graph.addedge(2, 3, 0, 4, true);
    graph.addedge(2, 4, 0, 5, true);
    graph.addedge(3, 5, 0, 7, true);
    graph.addedge(4, 5, 0, 8, true);
    graph.buildadjacency();
    return graph;
}

void LevelManager::loadlevels()
{
    levelcount = 10;

    levels[0].code = "1.1";
    levels[0].title = "Map the City";
    levels[0].topic = "Adjacency list, matrix and edge list";
    levels[0].mission = "Inspect the city graph. Use Step to see the adjacency list, matrix and edge list. Click any district to see its degree and neighbours.";
    levels[0].type = 0;
    levels[0].hint = "Hint: Press Step 3 times to see the adjacency list, the matrix and the edge list in the panel. Click Bridge: its degree is 3. Then press Check Result.";
    levels[0].source = 0;
    levels[0].target = 5;
    levels[0].expected = 3;
    levels[0].graph = makecitygraph();

    levels[1].code = "1.2";
    levels[1].title = "Scout the Districts";
    levels[1].topic = "BFS, DFS, components and cycle detection";
    levels[1].mission = "Run BFS and DFS from the Vault. The city has 1 component and it has a cycle.";
    levels[1].type = 1;
    levels[1].hint = "Hint: BFS visits in this order: Vault, Market, Bridge, Park, Port, Airfield. DFS goes deep first: Vault, Market, Park, Bridge, Port, Airfield. The city has 1 component and a cycle.";
    levels[1].source = 0;
    levels[1].target = 5;
    levels[1].expected = 6;
    levels[1].graph = makecitygraph();

    levels[2].code = "2.1";
    levels[2].title = "Fastest Escape";
    levels[2].topic = "Dijkstra";
    levels[2].mission = "Find the cheapest route from Vault to Airfield. Pick the smallest distance vertex each time and relax its edges.";
    levels[2].type = 2;
    levels[2].hint = "Hint: Always pick the smallest distance district. Follow Vault, Market, Bridge, Park, Port, Airfield. The final distance is 8 and the heat limit is 14, so finish all steps and check the result.";
    levels[2].source = 0;
    levels[2].target = 5;
    levels[2].expected = 8;
    levels[2].graph = makeweightedgraph();

    levels[3].code = "2.2";
    levels[3].title = "Toll Trap";
    levels[3].topic = "Bellman-Ford";
    levels[3].mission = "Some tolls are negative. Relax all edges again and again and find the cheapest route to the Airfield.";
    levels[3].type = 3;
    levels[3].hint = "Hint: Bellman Ford relaxes every edge again and again. Use the negative toll from Alley to Tunnel. The cheapest distance to Airfield is 3 and there is no reachable negative cycle.";
    levels[3].source = 0;
    levels[3].target = 4;
    levels[3].expected = 3;
    levels[3].graph = makedirectedgraph();

    levels[4].code = "3.1";
    levels[4].title = "Build the Tunnel";
    levels[4].topic = "Kruskal and Union-Find";
    levels[4].mission = "Take edges from smallest to largest. Accept an edge only if it joins two different groups.";
    levels[4].type = 4;
    levels[4].hint = "Hint: Kruskal takes edges from cheapest to costliest and skips an edge only when it makes a cycle. The tree has 5 edges and total weight 12.";
    levels[4].source = 0;
    levels[4].target = 5;
    levels[4].expected = 12;
    levels[4].graph = makemstgraph();

    levels[5].code = "3.2";
    levels[5].title = "Power the District";
    levels[5].topic = "Prim";
    levels[5].mission = "Grow one tree from A. Every time, add the cheapest edge that goes out of the tree.";
    levels[5].type = 5;
    levels[5].hint = "Hint: Prim starts at A and grows one tree. Every time add the cheapest edge that leaves the tree. The total also comes to 12 with 5 edges.";
    levels[5].source = 0;
    levels[5].target = 5;
    levels[5].expected = 12;
    levels[5].graph = makemstgraph();

    levels[6].code = "4.1";
    levels[6].title = "Schedule the Heist";
    levels[6].topic = "Topological sort, Kahn";
    levels[6].mission = "Put the tasks in an order where every task comes after the tasks it depends on.";
    levels[6].type = 6;
    levels[6].hint = "Hint: Only a task with no unfinished task before it can go next. One correct order is Plan, Tools, Crew, Tunnel, Alarm, Escape.";
    levels[6].source = 0;
    levels[6].target = 5;
    levels[6].expected = 6;
    levels[6].graph = makedaggraph();

    levels[7].code = "4.2";
    levels[7].title = "Crew Assignment";
    levels[7].topic = "Bipartite check, BFS two-colouring";
    levels[7].mission = "Split the crew into two groups so that no edge joins two people of the same group.";
    levels[7].type = 7;
    levels[7].hint = "Hint: Put A in group 0, then every neighbour must take the other group. Group 0 is A, B, C and group 1 is D, E, F. No edge joins the same group.";
    levels[7].source = 0;
    levels[7].target = 5;
    levels[7].expected = 1;
    levels[7].graph = makebipartitegraph();

    levels[8].code = "5.1";
    levels[8].title = "Find the Weak Point";
    levels[8].topic = "Bridges and articulation points";
    levels[8].mission = "Find the one street and the two districts whose removal breaks the network into more pieces.";
    levels[8].type = 8;
    levels[8].hint = "Hint: Test the street C to D. It is the only bridge, and C and D are the articulation points, because removing them splits the network.";
    levels[8].source = 0;
    levels[8].target = 5;
    levels[8].expected = 1;
    levels[8].graph = makeweakgraph();

    levels[9].code = "5.2";
    levels[9].title = "Escape Capacity";
    levels[9].topic = "Edmonds-Karp maximum flow";
    levels[9].mission = "Push as much flow as possible from Vault to Airfield without crossing any capacity.";
    levels[9].type = 9;
    levels[9].hint = "Hint: Keep pushing flow along routes that still have space, like Edmonds Karp does. The most the Vault can send out is 8 plus 6, so the max flow is 14.";
    levels[9].source = 0;
    levels[9].target = 5;
    levels[9].expected = 14;
    levels[9].graph = makeflowgraph();
}

int LevelManager::getlevelcount()
{
    return levelcount;
}

leveldef LevelManager::getlevel(int index)
{
    return levels[index];
}
