#ifndef LEVELMANAGER_H
#define LEVELMANAGER_H

#include <string>
#include "Graph.h"

struct leveldef
{
    std::string code;
    std::string title;
    std::string topic;
    std::string mission;
    std::string hint;
    int type;
    int source;
    int target;
    int expected;
    Graph graph;
};

class LevelManager
{
private:
    leveldef levels[10];
    int levelcount;

    Graph makecitygraph();
    Graph makeweightedgraph();
    Graph makedirectedgraph();
    Graph makemstgraph();
    Graph makedaggraph();
    Graph makebipartitegraph();
    Graph makeweakgraph();
    Graph makeflowgraph();

public:
    LevelManager();

    void loadlevels();
    int getlevelcount();
    leveldef getlevel(int index);
};

#endif
