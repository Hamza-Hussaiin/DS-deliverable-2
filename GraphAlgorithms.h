#ifndef GRAPHALGORITHMS_H
#define GRAPHALGORITHMS_H

#include <string>
#include "Graph.h"
#include "Containers.h"

struct algostep
{
    int node;
    int from;
    int to;
    int value;
    std::string text;
};

struct algoresult
{
    int values[16];
    int count;
    int total;
    bool ok;
    bool flag;
    int parent[16];
    int dist[16];
    int color[16];
    int edgefrom[40];
    int edgeto[40];
    int edgeweight[40];
    int edgecount;
};

class GraphAlgorithms
{
private:
    void addstep(dynarray<algostep>& steps, int node, int from, int to, int value, std::string text);
    void dfsvisit(Graph& graph, int v, bool visited[], int parentnode, dynarray<algostep>& steps, algoresult& result);
    void lowlinkvisit(Graph& graph, int v, int parentedge, int disc[], int low[], bool visited[], int& timer, dynarray<algostep>& steps, algoresult& bridges, algoresult& points);

public:
    GraphAlgorithms();

    algoresult runbfs(Graph& graph, int source, dynarray<algostep>& steps);
    algoresult rundfs(Graph& graph, int source, dynarray<algostep>& steps);
    algoresult countcomponents(Graph& graph, dynarray<algostep>& steps);
    bool hasundirectedcycle(Graph& graph);
    algoresult rundijkstra(Graph& graph, int source, dynarray<algostep>& steps);
    algoresult runbellmanford(Graph& graph, int source, dynarray<algostep>& steps);
    algoresult runkruskal(Graph& graph, dynarray<algostep>& steps);
    algoresult runprim(Graph& graph, int source, dynarray<algostep>& steps);
    algoresult runtoposort(Graph& graph, dynarray<algostep>& steps);
    algoresult runbipartite(Graph& graph, dynarray<algostep>& steps);
    void findbridgesandpoints(Graph& graph, dynarray<algostep>& steps, algoresult& bridges, algoresult& points);
    algoresult runmaxflow(Graph& graph, int source, int sink, dynarray<algostep>& steps);
    int heatcapacity(int optimalcost);
};

#endif
