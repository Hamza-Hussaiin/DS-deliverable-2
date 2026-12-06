#ifndef VALIDATOR_H
#define VALIDATOR_H

#include "Graph.h"
#include "GraphAlgorithms.h"

class Validator
{
public:
    Validator();

    bool checktraversal(Graph& graph, algoresult& result);
    bool checkpath(Graph& graph, algoresult& result, int source, int target);
    bool checkmst(Graph& graph, algoresult& result);
    bool checktopo(Graph& graph, algoresult& result);
    bool checkbipartite(Graph& graph, algoresult& result);
    bool checkbridges(Graph& graph, algoresult& bridges);
    bool checkflow(Graph& graph, algoresult& result, int source, int sink);
};

#endif
