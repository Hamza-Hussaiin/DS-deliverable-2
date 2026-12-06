#include <iostream>
#include "Graph.h"
#include "GraphAlgorithms.h"
#include "LevelManager.h"
#include "Validator.h"
#include "Containers.h"

class testrunner
{
private:
    int passed;
    int failed;

public:
    testrunner()
    {
        passed = 0;
        failed = 0;
    }

    void check(std::string name, bool condition)
    {
        if (condition)
        {
            passed = passed + 1;
            std::cout << "[PASS] " << name << "\n";
        }
        else
        {
            failed = failed + 1;
            std::cout << "[FAIL] " << name << "\n";
        }
    }

    int getpassed()
    {
        return passed;
    }

    int getfailed()
    {
        return failed;
    }
};

int main()
{
    testrunner runner;
    LevelManager manager;
    manager.loadlevels();
    GraphAlgorithms algorithms;
    Validator validator;

    std::cout << "Vault Heist Deliverable 2 - Test Suite\n";

    // level 1.1 representation
    {
        leveldef level = manager.getlevel(0);
        Graph graph = level.graph;
        runner.check("1.1 vertex count is 6", graph.getvertexcount() == 6);
        runner.check("1.1 edge count is 7", graph.getedgecount() == 7);
        runner.check("1.1 degree of Bridge is 3", graph.degree(2) == level.expected);
        runner.check("1.1 matrix Vault-Market is 1", graph.matrixvalue(0, 1) == 1);
        runner.check("1.1 matrix Vault-Airfield is 0", graph.matrixvalue(0, 5) == 0);
        runner.check("1.1 edge Vault-Park does not exist", graph.hasedge(0, 3) == false);
    }

    // level 1.2 BFS, DFS, components, cycle
    {
        leveldef level = manager.getlevel(1);
        Graph graph = level.graph;
        dynarray<algostep> steps;
        algoresult bfs = algorithms.runbfs(graph, 0, steps);
        runner.check("1.2 BFS visits 6 vertices", bfs.count == 6);
        runner.check("1.2 BFS first is Vault", bfs.values[0] == 0);
        runner.check("1.2 BFS order is 0 1 2 3 4 5", bfs.values[1] == 1 && bfs.values[2] == 2 && bfs.values[3] == 3 && bfs.values[4] == 4 && bfs.values[5] == 5);
        runner.check("1.2 BFS traversal is valid", validator.checktraversal(graph, bfs));
        dynarray<algostep> steps2;
        algoresult dfs = algorithms.rundfs(graph, 0, steps2);
        runner.check("1.2 DFS visits 6 vertices", dfs.count == 6);
        runner.check("1.2 DFS order is 0 1 3 2 4 5", dfs.values[1] == 1 && dfs.values[2] == 3 && dfs.values[3] == 2 && dfs.values[4] == 4 && dfs.values[5] == 5);
        dynarray<algostep> steps3;
        algoresult comp = algorithms.countcomponents(graph, steps3);
        runner.check("1.2 components is 1", comp.total == 1);
        runner.check("1.2 undirected cycle exists", algorithms.hasundirectedcycle(graph) == true);
    }

    // disconnected and single vertex cases
    {
        Graph graph;
        graph.addvertex(0, "A", 0, 0);
        graph.addvertex(1, "B", 10, 0);
        graph.addvertex(2, "C", 20, 0);
        graph.addedge(0, 1, 1, 0, false);
        graph.buildadjacency();
        dynarray<algostep> steps;
        algoresult comp = algorithms.countcomponents(graph, steps);
        runner.check("Edge case components of disconnected graph is 2", comp.total == 2);
        runner.check("Edge case tree has no cycle", algorithms.hasundirectedcycle(graph) == false);
        Graph single;
        single.addvertex(0, "Only", 0, 0);
        single.buildadjacency();
        dynarray<algostep> steps2;
        algoresult bfs = algorithms.runbfs(single, 0, steps2);
        runner.check("Edge case BFS single vertex", bfs.count == 1);
    }

    // level 2.1 Dijkstra
    {
        leveldef level = manager.getlevel(2);
        Graph graph = level.graph;
        dynarray<algostep> steps;
        algoresult result = algorithms.rundijkstra(graph, 0, steps);
        runner.check("2.1 Dijkstra distance to Airfield is 8", result.dist[5] == level.expected);
        runner.check("2.1 Dijkstra distance to Bridge is 3", result.dist[2] == 3);
        runner.check("2.1 Dijkstra path is valid", validator.checkpath(graph, result, 0, 5));
        runner.check("2.1 heat capacity is 14", algorithms.heatcapacity(8) == 14);
        int heatsum = 0;
        int si = 0;
        while (si < steps.size())
        {
            algostep onestep = steps.get(si);
            if (onestep.from == -1 && onestep.value > 0)
            {
                heatsum = heatsum + onestep.value;
            }
            si = si + 1;
        }
        runner.check("2.1 heat from settled roads equals 8", heatsum == 8);
        runner.check("2.1 heat stays under the capacity of 14", heatsum < 14);
        Graph bad;
        bad.addvertex(0, "A", 0, 0);
        bad.addvertex(1, "B", 10, 0);
        bad.addedge(0, 1, -1, 0, false);
        bad.buildadjacency();
        dynarray<algostep> steps2;
        algoresult rejected = algorithms.rundijkstra(bad, 0, steps2);
        runner.check("2.1 Dijkstra rejects negative edge", rejected.ok == false);
    }

    // level 2.2 Bellman-Ford
    {
        leveldef level = manager.getlevel(3);
        Graph graph = level.graph;
        dynarray<algostep> steps;
        algoresult result = algorithms.runbellmanford(graph, 0, steps);
        runner.check("2.2 Bellman-Ford distance to Airfield is 3", result.dist[4] == level.expected);
        runner.check("2.2 Bellman-Ford path is valid", validator.checkpath(graph, result, 0, 4));
        runner.check("2.2 no negative cycle in level graph", result.flag == false);
        Graph cycle;
        cycle.addvertex(0, "A", 0, 0);
        cycle.addvertex(1, "B", 10, 0);
        cycle.addvertex(2, "C", 20, 0);
        cycle.addedge(0, 1, 1, 0, true);
        cycle.addedge(1, 2, -1, 0, true);
        cycle.addedge(2, 1, -1, 0, true);
        cycle.buildadjacency();
        dynarray<algostep> steps2;
        algoresult detected = algorithms.runbellmanford(cycle, 0, steps2);
        runner.check("2.2 reachable negative cycle is detected", detected.flag == true);
        Graph far;
        far.addvertex(0, "A", 0, 0);
        far.addvertex(1, "B", 10, 0);
        far.addvertex(2, "C", 20, 0);
        far.addvertex(3, "D", 30, 0);
        far.addedge(0, 1, 1, 0, true);
        far.addedge(2, 3, -1, 0, true);
        far.addedge(3, 2, -1, 0, true);
        far.buildadjacency();
        dynarray<algostep> steps3;
        algoresult notdetected = algorithms.runbellmanford(far, 0, steps3);
        runner.check("2.2 unreachable negative cycle is not reported", notdetected.flag == false);
    }

    // level 3.1 and 3.2 MST
    {
        leveldef level = manager.getlevel(4);
        Graph graph = level.graph;
        dynarray<algostep> steps;
        algoresult kruskal = algorithms.runkruskal(graph, steps);
        runner.check("3.1 Kruskal total weight is 12", kruskal.total == level.expected);
        runner.check("3.1 Kruskal has V-1 edges", kruskal.edgecount == 5);
        runner.check("3.1 Kruskal MST is valid", validator.checkmst(graph, kruskal));
        leveldef level2 = manager.getlevel(5);
        Graph graph2 = level2.graph;
        dynarray<algostep> steps2;
        algoresult prim = algorithms.runprim(graph2, 0, steps2);
        runner.check("3.2 Prim total weight is 12", prim.total == level2.expected);
        runner.check("3.2 Prim MST is valid", validator.checkmst(graph2, prim));
        runner.check("3.2 Kruskal and Prim totals match", kruskal.total == prim.total);
    }

    // level 4.1 topological sort
    {
        leveldef level = manager.getlevel(6);
        Graph graph = level.graph;
        dynarray<algostep> steps;
        algoresult result = algorithms.runtoposort(graph, steps);
        runner.check("4.1 topo order has 6 vertices", result.count == 6);
        runner.check("4.1 topo order is valid", validator.checktopo(graph, result));
        Graph cyclic;
        cyclic.addvertex(0, "A", 0, 0);
        cyclic.addvertex(1, "B", 10, 0);
        cyclic.addedge(0, 1, 1, 0, true);
        cyclic.addedge(1, 0, 1, 0, true);
        cyclic.buildadjacency();
        dynarray<algostep> steps2;
        algoresult bad = algorithms.runtoposort(cyclic, steps2);
        runner.check("4.1 directed cycle is reported", bad.ok == false);
    }

    // level 4.2 bipartite
    {
        leveldef level = manager.getlevel(7);
        Graph graph = level.graph;
        dynarray<algostep> steps;
        algoresult result = algorithms.runbipartite(graph, steps);
        runner.check("4.2 level graph is bipartite", result.ok == true);
        runner.check("4.2 colouring is valid", validator.checkbipartite(graph, result));
        Graph odd;
        odd.addvertex(0, "A", 0, 0);
        odd.addvertex(1, "B", 10, 0);
        odd.addvertex(2, "C", 20, 0);
        odd.addedge(0, 1, 1, 0, false);
        odd.addedge(1, 2, 1, 0, false);
        odd.addedge(2, 0, 1, 0, false);
        odd.buildadjacency();
        dynarray<algostep> steps2;
        algoresult bad = algorithms.runbipartite(odd, steps2);
        runner.check("4.2 odd cycle is not bipartite", bad.ok == false);
    }

    // level 5.1 bridges and articulation points
    {
        leveldef level = manager.getlevel(8);
        Graph graph = level.graph;
        dynarray<algostep> steps;
        algoresult bridges;
        algoresult points;
        algorithms.findbridgesandpoints(graph, steps, bridges, points);
        runner.check("5.1 bridge count is 1", bridges.edgecount == level.expected);
        runner.check("5.1 bridge is C-D", bridges.edgefrom[0] == 2 && bridges.edgeto[0] == 3);
        runner.check("5.1 articulation count is 2", points.count == 2);
        runner.check("5.1 bridges are valid", validator.checkbridges(graph, bridges));
        Graph cycle;
        cycle.addvertex(0, "A", 0, 0);
        cycle.addvertex(1, "B", 10, 0);
        cycle.addvertex(2, "C", 20, 0);
        cycle.addedge(0, 1, 1, 0, false);
        cycle.addedge(1, 2, 1, 0, false);
        cycle.addedge(2, 0, 1, 0, false);
        cycle.buildadjacency();
        dynarray<algostep> steps2;
        algoresult bridges2;
        algoresult points2;
        algorithms.findbridgesandpoints(cycle, steps2, bridges2, points2);
        runner.check("5.1 simple cycle has no bridge", bridges2.edgecount == 0);
        runner.check("5.1 simple cycle has no articulation point", points2.count == 0);
    }

    // level 5.2 max flow
    {
        leveldef level = manager.getlevel(9);
        Graph graph = level.graph;
        dynarray<algostep> steps;
        algoresult result = algorithms.runmaxflow(graph, 0, 5, steps);
        runner.check("5.2 max flow is 14", result.total == level.expected);
        runner.check("5.2 max flow passes capacity check", validator.checkflow(graph, result, 0, 5));
        runner.check("5.2 max flow equals source cut capacity 14", result.total == 14);
    }

    std::cout << "\nTest Summary: " << inttostring(runner.getpassed()) << " passed, " << inttostring(runner.getfailed()) << " failed\n";
    if (runner.getfailed() == 0)
    {
        return 0;
    }
    return 1;
}
