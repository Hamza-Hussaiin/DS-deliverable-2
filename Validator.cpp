#include "Validator.h"

Validator::Validator()
{
}

bool Validator::checktraversal(Graph& graph, algoresult& result)
{
    if (result.count <= 0)
    {
        return false;
    }
    bool seen[16];
    int i = 0;
    while (i < 16)
    {
        seen[i] = false;
        i = i + 1;
    }
    int k = 0;
    while (k < result.count)
    {
        int v = result.values[k];
        if (v < 0 || v >= graph.getvertexcount())
        {
            return false;
        }
        if (seen[v])
        {
            return false;
        }
        seen[v] = true;
        if (k > 0 && result.parent[v] != -1)
        {
            if (!graph.hasedge(result.parent[v], v))
            {
                return false;
            }
        }
        k = k + 1;
    }
    return true;
}

bool Validator::checkpath(Graph& graph, algoresult& result, int source, int target)
{
    if (result.dist[target] < 0)
    {
        return false;
    }
    int total = 0;
    int v = target;
    int guard = 0;
    while (v != source)
    {
        int p = result.parent[v];
        if (p == -1)
        {
            return false;
        }
        if (!graph.hasedge(p, v))
        {
            return false;
        }
        int e = 0;
        bool found = false;
        while (e < graph.getedgecount())
        {
            edge ed = graph.getedge(e);
            if (ed.from == p && ed.to == v)
            {
                total = total + ed.weight;
                found = true;
            }
            if (!ed.directed && ed.from == v && ed.to == p)
            {
                total = total + ed.weight;
                found = true;
            }
            e = e + 1;
        }
        if (!found)
        {
            return false;
        }
        v = p;
        guard = guard + 1;
        if (guard > 20)
        {
            return false;
        }
    }
    return total == result.dist[target];
}

bool Validator::checkmst(Graph& graph, algoresult& result)
{
    if (result.edgecount != graph.getvertexcount() - 1)
    {
        return false;
    }
    unionfind uf;
    uf.init(graph.getvertexcount());
    int total = 0;
    int i = 0;
    while (i < result.edgecount)
    {
        if (!graph.hasedge(result.edgefrom[i], result.edgeto[i]))
        {
            return false;
        }
        if (uf.connected(result.edgefrom[i], result.edgeto[i]))
        {
            return false;
        }
        uf.unite(result.edgefrom[i], result.edgeto[i]);
        total = total + result.edgeweight[i];
        i = i + 1;
    }
    if (total != result.total)
    {
        return false;
    }
    int v = 1;
    while (v < graph.getvertexcount())
    {
        if (!uf.connected(0, v))
        {
            return false;
        }
        v = v + 1;
    }
    return true;
}

bool Validator::checktopo(Graph& graph, algoresult& result)
{
    if (!result.ok)
    {
        return false;
    }
    if (result.count != graph.getvertexcount())
    {
        return false;
    }
    int pos[16];
    int i = 0;
    while (i < 16)
    {
        pos[i] = -1;
        i = i + 1;
    }
    int k = 0;
    while (k < result.count)
    {
        pos[result.values[k]] = k;
        k = k + 1;
    }
    int e = 0;
    while (e < graph.getedgecount())
    {
        edge ed = graph.getedge(e);
        if (ed.directed)
        {
            if (pos[ed.from] >= pos[ed.to])
            {
                return false;
            }
        }
        e = e + 1;
    }
    return true;
}

bool Validator::checkbipartite(Graph& graph, algoresult& result)
{
    if (!result.ok)
    {
        return false;
    }
    int e = 0;
    while (e < graph.getedgecount())
    {
        edge ed = graph.getedge(e);
        if (result.color[ed.from] == result.color[ed.to])
        {
            return false;
        }
        e = e + 1;
    }
    return true;
}

bool Validator::checkbridges(Graph& graph, algoresult& bridges)
{
    // short note: remove each bridge and count components again
    int i = 0;
    while (i < bridges.edgecount)
    {
        int skipfrom = bridges.edgefrom[i];
        int skipto = bridges.edgeto[i];
        bool visited[16];
        int v = 0;
        while (v < 16)
        {
            visited[v] = false;
            v = v + 1;
        }
        int components = 0;
        int start = 0;
        while (start < graph.getvertexcount())
        {
            if (!visited[start])
            {
                components = components + 1;
                intqueue queue;
                queue.push(start);
                visited[start] = true;
                while (!queue.empty())
                {
                    int node = queue.pop();
                    int j = 0;
                    while (j < graph.getadjcount(node))
                    {
                        edge ed = graph.getedge(graph.getadjedge(node, j));
                        int other = ed.from == node ? ed.to : ed.from;
                        bool isskipped = (ed.from == skipfrom && ed.to == skipto) || (ed.from == skipto && ed.to == skipfrom);
                        if (!isskipped && !visited[other])
                        {
                            visited[other] = true;
                            queue.push(other);
                        }
                        j = j + 1;
                    }
                }
            }
            start = start + 1;
        }
        if (components < 2)
        {
            return false;
        }
        i = i + 1;
    }
    return true;
}

bool Validator::checkflow(Graph& graph, algoresult& result, int source, int sink)
{
    int sourcecap = 0;
    int sinkcap = 0;
    int e = 0;
    while (e < graph.getedgecount())
    {
        edge ed = graph.getedge(e);
        if (ed.from == source)
        {
            sourcecap = sourcecap + ed.capacity;
        }
        if (ed.to == sink)
        {
            sinkcap = sinkcap + ed.capacity;
        }
        e = e + 1;
    }
    if (result.total > sourcecap)
    {
        return false;
    }
    if (result.total > sinkcap)
    {
        return false;
    }
    return result.total >= 0;
}
