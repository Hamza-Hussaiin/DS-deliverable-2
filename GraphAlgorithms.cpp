#include "GraphAlgorithms.h"
#include <cmath>

GraphAlgorithms::GraphAlgorithms()
{
}

void GraphAlgorithms::addstep(dynarray<algostep>& steps, int node, int from, int to, int value, std::string text)
{
    algostep step;
    step.node = node;
    step.from = from;
    step.to = to;
    step.value = value;
    step.text = text;
    steps.push(step);
}

void GraphAlgorithms::dfsvisit(Graph& graph, int v, bool visited[], int parentnode, dynarray<algostep>& steps, algoresult& result)
{
    visited[v] = true;
    result.values[result.count] = v;
    result.count = result.count + 1;
    result.parent[v] = parentnode;
    addstep(steps, v, parentnode, v, result.count, "DFS visits " + graph.getvertex(v).label);
    int i = 0;
    while (i < graph.getadjcount(v))
    {
        edge e = graph.getedge(graph.getadjedge(v, i));
        int other = e.from == v ? e.to : e.from;
        if (e.directed)
        {
            other = e.to;
        }
        if (!visited[other])
        {
            dfsvisit(graph, other, visited, v, steps, result);
        }
        i = i + 1;
    }
}

algoresult GraphAlgorithms::runbfs(Graph& graph, int source, dynarray<algostep>& steps)
{
    algoresult result;
    result.count = 0;
    result.total = 0;
    result.ok = true;
    result.flag = false;
    result.edgecount = 0;
    bool visited[16];
    int i = 0;
    while (i < 16)
    {
        visited[i] = false;
        result.parent[i] = -1;
        result.dist[i] = -1;
        i = i + 1;
    }
    intqueue queue;
    visited[source] = true;
    result.dist[source] = 0;
    queue.push(source);
    addstep(steps, source, -1, source, 0, "BFS starts at " + graph.getvertex(source).label + ", queue: " + graph.getvertex(source).label);
    while (!queue.empty())
    {
        int v = queue.pop();
        result.values[result.count] = v;
        result.count = result.count + 1;
        addstep(steps, v, -1, v, result.dist[v], "BFS visits " + graph.getvertex(v).label + " at layer " + inttostring(result.dist[v]));
        int j = 0;
        while (j < graph.getadjcount(v))
        {
            edge e = graph.getedge(graph.getadjedge(v, j));
            int other = e.from == v ? e.to : e.from;
            if (e.directed)
            {
                other = e.to;
            }
            if (!visited[other])
            {
                visited[other] = true;
                result.parent[other] = v;
                result.dist[other] = result.dist[v] + 1;
                queue.push(other);
                addstep(steps, other, v, other, result.dist[other], "BFS adds " + graph.getvertex(other).label + " to queue");
            }
            j = j + 1;
        }
    }
    result.total = result.count;
    return result;
}

algoresult GraphAlgorithms::rundfs(Graph& graph, int source, dynarray<algostep>& steps)
{
    algoresult result;
    result.count = 0;
    result.total = 0;
    result.ok = true;
    result.flag = false;
    result.edgecount = 0;
    bool visited[16];
    int i = 0;
    while (i < 16)
    {
        visited[i] = false;
        result.parent[i] = -1;
        i = i + 1;
    }
    addstep(steps, source, -1, source, 0, "DFS starts at " + graph.getvertex(source).label);
    dfsvisit(graph, source, visited, -1, steps, result);
    result.total = result.count;
    return result;
}

algoresult GraphAlgorithms::countcomponents(Graph& graph, dynarray<algostep>& steps)
{
    algoresult result;
    result.count = 0;
    result.total = 0;
    result.ok = true;
    result.flag = false;
    result.edgecount = 0;
    bool visited[16];
    int i = 0;
    while (i < 16)
    {
        visited[i] = false;
        i = i + 1;
    }
    int v = 0;
    while (v < graph.getvertexcount())
    {
        if (!visited[v])
        {
            result.total = result.total + 1;
            dynarray<algostep> innersteps;
            algoresult part;
            part.count = 0;
            part.edgecount = 0;
            dfsvisit(graph, v, visited, -1, innersteps, part);
            int k = 0;
            while (k < innersteps.size())
            {
                steps.push(innersteps.get(k));
                k = k + 1;
            }
            addstep(steps, v, -1, v, result.total, "Component " + inttostring(result.total) + " found from " + graph.getvertex(v).label);
        }
        v = v + 1;
    }
    result.count = graph.getvertexcount();
    return result;
}

bool GraphAlgorithms::hasundirectedcycle(Graph& graph)
{
    int n = graph.getvertexcount();
    unionfind uf;
    uf.init(n);
    int e = 0;
    while (e < graph.getedgecount())
    {
        edge item = graph.getedge(e);
        if (!item.directed)
        {
            if (uf.connected(item.from, item.to))
            {
                return true;
            }
            uf.unite(item.from, item.to);
        }
        e = e + 1;
    }
    return false;
}

algoresult GraphAlgorithms::rundijkstra(Graph& graph, int source, dynarray<algostep>& steps)
{
    algoresult result;
    result.count = 0;
    result.total = 0;
    result.ok = true;
    result.flag = false;
    result.edgecount = 0;
    int n = graph.getvertexcount();
    int e = 0;
    while (e < graph.getedgecount())
    {
        if (graph.getedge(e).weight < 0)
        {
            result.ok = false;
            addstep(steps, source, -1, source, 0, "Dijkstra stopped: negative edge found");
            return result;
        }
        e = e + 1;
    }
    const int inf = 1000000;
    bool done[16];
    int i = 0;
    while (i < 16)
    {
        result.dist[i] = inf;
        result.parent[i] = -1;
        done[i] = false;
        i = i + 1;
    }
    result.dist[source] = 0;
    minheap heap;
    heap.push(0, source);
    addstep(steps, source, -1, source, 0, "Dijkstra starts, dist of source is 0");
    while (!heap.empty())
    {
        heapitem item = heap.pop();
        int v = item.node;
        if (done[v])
        {
            continue;
        }
        if (item.key != result.dist[v])
        {
            continue;
        }
        done[v] = true;
        result.values[result.count] = v;
        result.count = result.count + 1;
        int stepvalue = 0;
        if (result.parent[v] >= 0)
        {
            stepvalue = result.dist[v] - result.dist[result.parent[v]];
        }
        addstep(steps, v, -1, v, stepvalue, "Dijkstra settles " + graph.getvertex(v).label + " dist " + inttostring(result.dist[v]));
        int j = 0;
        while (j < graph.getadjcount(v))
        {
            edge ed = graph.getedge(graph.getadjedge(v, j));
            int other = ed.from == v ? ed.to : ed.from;
            if (ed.directed)
            {
                other = ed.to;
            }
            int newdist = result.dist[v] + ed.weight;
            if (newdist < result.dist[other])
            {
                result.dist[other] = newdist;
                result.parent[other] = v;
                heap.push(newdist, other);
                addstep(steps, other, v, other, newdist, "Relax edge to " + graph.getvertex(other).label + ", new dist " + inttostring(newdist));
            }
            j = j + 1;
        }
    }
    int k = 0;
    while (k < n)
    {
        if (result.dist[k] >= inf)
        {
            result.dist[k] = -1;
        }
        k = k + 1;
    }
    return result;
}

algoresult GraphAlgorithms::runbellmanford(Graph& graph, int source, dynarray<algostep>& steps)
{
    algoresult result;
    result.count = 0;
    result.total = 0;
    result.ok = true;
    result.flag = false;
    result.edgecount = 0;
    const int inf = 1000000;
    int n = graph.getvertexcount();
    int i = 0;
    while (i < 16)
    {
        result.dist[i] = inf;
        result.parent[i] = -1;
        i = i + 1;
    }
    result.dist[source] = 0;
    addstep(steps, source, -1, source, 0, "Bellman-Ford starts, dist of source is 0");
    int pass = 0;
    while (pass < n - 1)
    {
        bool changed = false;
        int e = 0;
        while (e < graph.getedgecount())
        {
            edge ed = graph.getedge(e);
            if (result.dist[ed.from] != inf && result.dist[ed.from] + ed.weight < result.dist[ed.to])
            {
                result.dist[ed.to] = result.dist[ed.from] + ed.weight;
                result.parent[ed.to] = ed.from;
                changed = true;
                addstep(steps, ed.to, ed.from, ed.to, result.dist[ed.to], "Pass " + inttostring(pass + 1) + ": relax " + graph.getvertex(ed.from).label + " -> " + graph.getvertex(ed.to).label + ", dist " + inttostring(result.dist[ed.to]));
            }
            e = e + 1;
        }
        if (!changed)
        {
            break;
        }
        pass = pass + 1;
    }
    // short note: one extra pass checks a reachable negative cycle
    int e = 0;
    while (e < graph.getedgecount())
    {
        edge ed = graph.getedge(e);
        if (result.dist[ed.from] != inf && result.dist[ed.from] + ed.weight < result.dist[ed.to])
        {
            result.flag = true;
            result.ok = false;
            addstep(steps, ed.to, ed.from, ed.to, 0, "Negative cycle reachable from source");
            break;
        }
        e = e + 1;
    }
    int k = 0;
    while (k < n)
    {
        if (result.dist[k] >= inf)
        {
            result.dist[k] = -1;
        }
        else
        {
            result.values[result.count] = k;
            result.count = result.count + 1;
        }
        k = k + 1;
    }
    return result;
}

algoresult GraphAlgorithms::runkruskal(Graph& graph, dynarray<algostep>& steps)
{
    algoresult result;
    result.count = 0;
    result.total = 0;
    result.ok = true;
    result.flag = false;
    result.edgecount = 0;
    int m = graph.getedgecount();
    int order[40];
    int i = 0;
    while (i < m)
    {
        order[i] = i;
        i = i + 1;
    }
    // short note: simple bubble sort by weight, graphs are small
    int a = 0;
    while (a < m)
    {
        int b = 0;
        while (b < m - 1 - a)
        {
            if (graph.getedge(order[b]).weight > graph.getedge(order[b + 1]).weight)
            {
                int temp = order[b];
                order[b] = order[b + 1];
                order[b + 1] = temp;
            }
            b = b + 1;
        }
        a = a + 1;
    }
    unionfind uf;
    uf.init(graph.getvertexcount());
    int k = 0;
    while (k < m)
    {
        edge ed = graph.getedge(order[k]);
        if (uf.unite(ed.from, ed.to))
        {
            result.edgefrom[result.edgecount] = ed.from;
            result.edgeto[result.edgecount] = ed.to;
            result.edgeweight[result.edgecount] = ed.weight;
            result.edgecount = result.edgecount + 1;
            result.total = result.total + ed.weight;
            addstep(steps, ed.to, ed.from, ed.to, ed.weight, "Kruskal accepts " + graph.getvertex(ed.from).label + " - " + graph.getvertex(ed.to).label + " weight " + inttostring(ed.weight));
        }
        else
        {
            addstep(steps, ed.to, ed.from, ed.to, ed.weight, "Kruskal rejects " + graph.getvertex(ed.from).label + " - " + graph.getvertex(ed.to).label + ", it makes a cycle");
        }
        k = k + 1;
    }
    result.count = result.edgecount;
    if (result.edgecount != graph.getvertexcount() - 1)
    {
        result.flag = true;
    }
    return result;
}

algoresult GraphAlgorithms::runprim(Graph& graph, int source, dynarray<algostep>& steps)
{
    algoresult result;
    result.count = 0;
    result.total = 0;
    result.ok = true;
    result.flag = false;
    result.edgecount = 0;
    const int inf = 1000000;
    int key[16];
    bool intree[16];
    int i = 0;
    while (i < 16)
    {
        key[i] = inf;
        result.parent[i] = -1;
        intree[i] = false;
        i = i + 1;
    }
    key[source] = 0;
    minheap heap;
    heap.push(0, source);
    addstep(steps, source, -1, source, 0, "Prim starts at " + graph.getvertex(source).label);
    while (!heap.empty())
    {
        heapitem item = heap.pop();
        int v = item.node;
        if (intree[v])
        {
            continue;
        }
        if (item.key != key[v])
        {
            continue;
        }
        intree[v] = true;
        result.values[result.count] = v;
        result.count = result.count + 1;
        if (result.parent[v] != -1)
        {
            result.edgefrom[result.edgecount] = result.parent[v];
            result.edgeto[result.edgecount] = v;
            result.edgeweight[result.edgecount] = key[v];
            result.edgecount = result.edgecount + 1;
            result.total = result.total + key[v];
            addstep(steps, v, result.parent[v], v, key[v], "Prim adds " + graph.getvertex(v).label + " with edge weight " + inttostring(key[v]));
        }
        int j = 0;
        while (j < graph.getadjcount(v))
        {
            edge ed = graph.getedge(graph.getadjedge(v, j));
            int other = ed.from == v ? ed.to : ed.from;
            if (!intree[other] && ed.weight < key[other])
            {
                key[other] = ed.weight;
                result.parent[other] = v;
                heap.push(key[other], other);
            }
            j = j + 1;
        }
    }
    if (result.edgecount != graph.getvertexcount() - 1)
    {
        result.flag = true;
    }
    return result;
}

algoresult GraphAlgorithms::runtoposort(Graph& graph, dynarray<algostep>& steps)
{
    algoresult result;
    result.count = 0;
    result.total = 0;
    result.ok = true;
    result.flag = false;
    result.edgecount = 0;
    int n = graph.getvertexcount();
    int indegree[16];
    int i = 0;
    while (i < 16)
    {
        indegree[i] = 0;
        i = i + 1;
    }
    int e = 0;
    while (e < graph.getedgecount())
    {
        edge ed = graph.getedge(e);
        indegree[ed.to] = indegree[ed.to] + 1;
        e = e + 1;
    }
    intqueue queue;
    int v = 0;
    while (v < n)
    {
        if (indegree[v] == 0)
        {
            queue.push(v);
        }
        v = v + 1;
    }
    addstep(steps, -1, -1, -1, 0, "Kahn starts with all zero indegree vertices");
    while (!queue.empty())
    {
        int node = queue.pop();
        result.values[result.count] = node;
        result.count = result.count + 1;
        addstep(steps, node, -1, node, result.count, "Topo order position " + inttostring(result.count) + ": " + graph.getvertex(node).label);
        int j = 0;
        while (j < graph.getadjcount(node))
        {
            edge ed = graph.getedge(graph.getadjedge(node, j));
            if (ed.directed)
            {
                indegree[ed.to] = indegree[ed.to] - 1;
                if (indegree[ed.to] == 0)
                {
                    queue.push(ed.to);
                }
            }
            j = j + 1;
        }
    }
    if (result.count != n)
    {
        result.ok = false;
        result.flag = true;
        addstep(steps, -1, -1, -1, 0, "No topo order: directed cycle exists");
    }
    result.total = result.count;
    return result;
}

algoresult GraphAlgorithms::runbipartite(Graph& graph, dynarray<algostep>& steps)
{
    algoresult result;
    result.count = 0;
    result.total = 0;
    result.ok = true;
    result.flag = false;
    result.edgecount = 0;
    int n = graph.getvertexcount();
    int i = 0;
    while (i < 16)
    {
        result.color[i] = -1;
        i = i + 1;
    }
    int start = 0;
    while (start < n)
    {
        if (result.color[start] != -1)
        {
            start = start + 1;
            continue;
        }
        result.color[start] = 0;
        intqueue queue;
        queue.push(start);
        addstep(steps, start, -1, start, 0, "Colour " + graph.getvertex(start).label + " as group 0");
        while (!queue.empty())
        {
            int v = queue.pop();
            result.values[result.count] = v;
            result.count = result.count + 1;
            int j = 0;
            while (j < graph.getadjcount(v))
            {
                edge ed = graph.getedge(graph.getadjedge(v, j));
                int other = ed.from == v ? ed.to : ed.from;
                if (result.color[other] == -1)
                {
                    result.color[other] = 1 - result.color[v];
                    queue.push(other);
                    addstep(steps, other, v, other, result.color[other], "Colour " + graph.getvertex(other).label + " as group " + inttostring(result.color[other]));
                }
                else if (result.color[other] == result.color[v])
                {
                    result.ok = false;
                    result.flag = true;
                    addstep(steps, other, v, other, 0, "Conflict: " + graph.getvertex(v).label + " and " + graph.getvertex(other).label + " have same colour");
                    return result;
                }
                j = j + 1;
            }
        }
        start = start + 1;
    }
    return result;
}

void GraphAlgorithms::lowlinkvisit(Graph& graph, int v, int parentedge, int disc[], int low[], bool visited[], int& timer, dynarray<algostep>& steps, algoresult& bridges, algoresult& points)
{
    visited[v] = true;
    timer = timer + 1;
    disc[v] = timer;
    low[v] = timer;
    int children = 0;
    addstep(steps, v, -1, v, timer, "DFS low-link visits " + graph.getvertex(v).label + ", disc " + inttostring(timer));
    int i = 0;
    while (i < graph.getadjcount(v))
    {
        int edgeindex = graph.getadjedge(v, i);
        edge ed = graph.getedge(edgeindex);
        int other = ed.from == v ? ed.to : ed.from;
        if (edgeindex == parentedge)
        {
            i = i + 1;
            continue;
        }
        if (!visited[other])
        {
            children = children + 1;
            lowlinkvisit(graph, other, edgeindex, disc, low, visited, timer, steps, bridges, points);
            if (low[other] < low[v])
            {
                low[v] = low[other];
            }
            if (low[other] > disc[v])
            {
                bridges.edgefrom[bridges.edgecount] = v;
                bridges.edgeto[bridges.edgecount] = other;
                bridges.edgecount = bridges.edgecount + 1;
                addstep(steps, other, v, other, 0, "Bridge found: " + graph.getvertex(v).label + " - " + graph.getvertex(other).label);
            }
            if (parentedge != -1 && low[other] >= disc[v])
            {
                bool already = false;
                int k = 0;
                while (k < points.count)
                {
                    if (points.values[k] == v)
                    {
                        already = true;
                    }
                    k = k + 1;
                }
                if (!already)
                {
                    points.values[points.count] = v;
                    points.count = points.count + 1;
                    addstep(steps, v, -1, v, 0, "Articulation point: " + graph.getvertex(v).label);
                }
            }
        }
        else
        {
            if (disc[other] < low[v])
            {
                low[v] = disc[other];
            }
        }
        i = i + 1;
    }
    if (parentedge == -1 && children > 1)
    {
        points.values[points.count] = v;
        points.count = points.count + 1;
        addstep(steps, v, -1, v, 0, "Articulation point (root): " + graph.getvertex(v).label);
    }
}

void GraphAlgorithms::findbridgesandpoints(Graph& graph, dynarray<algostep>& steps, algoresult& bridges, algoresult& points)
{
    bridges.count = 0;
    bridges.total = 0;
    bridges.ok = true;
    bridges.flag = false;
    bridges.edgecount = 0;
    points.count = 0;
    points.total = 0;
    points.ok = true;
    points.flag = false;
    points.edgecount = 0;
    int disc[16];
    int low[16];
    bool visited[16];
    int i = 0;
    while (i < 16)
    {
        disc[i] = 0;
        low[i] = 0;
        visited[i] = false;
        i = i + 1;
    }
    int timer = 0;
    int v = 0;
    while (v < graph.getvertexcount())
    {
        if (!visited[v])
        {
            lowlinkvisit(graph, v, -1, disc, low, visited, timer, steps, bridges, points);
        }
        v = v + 1;
    }
    bridges.total = bridges.edgecount;
    points.total = points.count;
}

algoresult GraphAlgorithms::runmaxflow(Graph& graph, int source, int sink, dynarray<algostep>& steps)
{
    algoresult result;
    result.count = 0;
    result.total = 0;
    result.ok = true;
    result.flag = false;
    result.edgecount = 0;
    int n = graph.getvertexcount();
    int residual[16][16];
    int r = 0;
    while (r < 16)
    {
        int c = 0;
        while (c < 16)
        {
            residual[r][c] = 0;
            c = c + 1;
        }
        r = r + 1;
    }
    int e = 0;
    while (e < graph.getedgecount())
    {
        edge ed = graph.getedge(e);
        residual[ed.from][ed.to] = residual[ed.from][ed.to] + ed.capacity;
        e = e + 1;
    }
    addstep(steps, source, -1, source, 0, "Edmonds-Karp starts at source " + graph.getvertex(source).label);
    while (true)
    {
        // short note: BFS in residual graph finds the augmenting path
        int parent[16];
        int i = 0;
        while (i < 16)
        {
            parent[i] = -1;
            i = i + 1;
        }
        intqueue queue;
        queue.push(source);
        parent[source] = source;
        while (!queue.empty())
        {
            int v = queue.pop();
            int to = 0;
            while (to < n)
            {
                if (parent[to] == -1 && residual[v][to] > 0)
                {
                    parent[to] = v;
                    queue.push(to);
                }
                to = to + 1;
            }
        }
        if (parent[sink] == -1)
        {
            break;
        }
        int flow = 1000000;
        int v = sink;
        while (v != source)
        {
            int p = parent[v];
            if (residual[p][v] < flow)
            {
                flow = residual[p][v];
            }
            v = p;
        }
        v = sink;
        while (v != source)
        {
            int p = parent[v];
            residual[p][v] = residual[p][v] - flow;
            residual[v][p] = residual[v][p] + flow;
            v = p;
        }
        result.total = result.total + flow;
        result.values[result.count] = flow;
        result.count = result.count + 1;
        addstep(steps, sink, -1, sink, flow, "Augmenting path found, push flow " + inttostring(flow) + ", total flow " + inttostring(result.total));
    }
    addstep(steps, sink, -1, sink, result.total, "No augmenting path left, max flow is " + inttostring(result.total));
    return result;
}

int GraphAlgorithms::heatcapacity(int optimalcost)
{
    double value = ceil(1.5 * (double)optimalcost) + 2.0;
    return (int)value;
}
