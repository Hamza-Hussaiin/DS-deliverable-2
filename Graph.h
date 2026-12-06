#ifndef GRAPH_H
#define GRAPH_H

#include <string>
#include "Containers.h"

struct vertex
{
    int id;
    std::string label;
    float x;
    float y;
};

struct edge
{
    int id;
    int from;
    int to;
    int weight;
    int capacity;
    bool directed;
};

class Graph
{
private:
    vertex vertices[16];
    edge edges[40];
    int adj[16][40];
    int adjcount[16];
    int vertexcount;
    int edgecount;

public:
    Graph();

    void clear();
    int addvertex(int id, std::string label, float x, float y);
    void addedge(int from, int to, int weight, int capacity, bool directed);
    void buildadjacency();

    int getvertexcount() const;
    int getedgecount() const;
    vertex getvertex(int index) const;
    edge getedge(int index) const;

    int getadjcount(int v) const;
    int getadjedge(int v, int index) const;
    int degree(int v) const;
    bool hasedge(int from, int to) const;
    int matrixvalue(int from, int to) const;
    std::string adjacencytext() const;
    std::string matrixtext() const;
    std::string edgelisttext() const;
};

#endif
