#include "Graph.h"

Graph::Graph()
{
    vertexcount = 0;
    edgecount = 0;
}

void Graph::clear()
{
    vertexcount = 0;
    edgecount = 0;
    int i = 0;
    while (i < 16)
    {
        adjcount[i] = 0;
        i = i + 1;
    }
}

int Graph::addvertex(int id, std::string label, float x, float y)
{
    vertices[vertexcount].id = id;
    vertices[vertexcount].label = label;
    vertices[vertexcount].x = x;
    vertices[vertexcount].y = y;
    int index = vertexcount;
    vertexcount = vertexcount + 1;
    return index;
}

void Graph::addedge(int from, int to, int weight, int capacity, bool directed)
{
    edges[edgecount].id = edgecount;
    edges[edgecount].from = from;
    edges[edgecount].to = to;
    edges[edgecount].weight = weight;
    edges[edgecount].capacity = capacity;
    edges[edgecount].directed = directed;
    edgecount = edgecount + 1;
}

void Graph::buildadjacency()
{
    int i = 0;
    while (i < 16)
    {
        adjcount[i] = 0;
        i = i + 1;
    }
    int e = 0;
    while (e < edgecount)
    {
        int from = edges[e].from;
        adj[from][adjcount[from]] = e;
        adjcount[from] = adjcount[from] + 1;
        if (!edges[e].directed)
        {
            int to = edges[e].to;
            adj[to][adjcount[to]] = e;
            adjcount[to] = adjcount[to] + 1;
        }
        e = e + 1;
    }
}

int Graph::getvertexcount() const
{
    return vertexcount;
}

int Graph::getedgecount() const
{
    return edgecount;
}

vertex Graph::getvertex(int index) const
{
    return vertices[index];
}

edge Graph::getedge(int index) const
{
    return edges[index];
}

int Graph::getadjcount(int v) const
{
    return adjcount[v];
}

int Graph::getadjedge(int v, int index) const
{
    return adj[v][index];
}

int Graph::degree(int v) const
{
    return adjcount[v];
}

bool Graph::hasedge(int from, int to) const
{
    int e = 0;
    while (e < edgecount)
    {
        if (edges[e].from == from && edges[e].to == to)
        {
            return true;
        }
        if (!edges[e].directed && edges[e].from == to && edges[e].to == from)
        {
            return true;
        }
        e = e + 1;
    }
    return false;
}

int Graph::matrixvalue(int from, int to) const
{
    if (hasedge(from, to))
    {
        return 1;
    }
    return 0;
}

std::string Graph::adjacencytext() const
{
    std::string text = "";
    int v = 0;
    while (v < vertexcount)
    {
        text = text + vertices[v].label + ":";
        int i = 0;
        while (i < adjcount[v])
        {
            edge e = edges[adj[v][i]];
            int other = e.from == v ? e.to : e.from;
            if (e.directed)
            {
                other = e.to;
            }
            text = text + " " + vertices[other].label;
            i = i + 1;
        }
        text = text + "\n";
        v = v + 1;
    }
    return text;
}

std::string Graph::matrixtext() const
{
    std::string text = "";
    int r = 0;
    while (r < vertexcount)
    {
        int c = 0;
        while (c < vertexcount)
        {
            text = text + inttostring(matrixvalue(r, c)) + " ";
            c = c + 1;
        }
        text = text + "\n";
        r = r + 1;
    }
    return text;
}

std::string Graph::edgelisttext() const
{
    std::string text = "";
    int e = 0;
    while (e < edgecount)
    {
        text = text + vertices[edges[e].from].label;
        if (edges[e].directed)
        {
            text = text + " -> ";
        }
        else
        {
            text = text + " - ";
        }
        text = text + vertices[edges[e].to].label;
        text = text + " w=" + inttostring(edges[e].weight);
        text = text + " c=" + inttostring(edges[e].capacity) + "\n";
        e = e + 1;
    }
    return text;
}
