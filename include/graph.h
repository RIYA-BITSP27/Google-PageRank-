#ifndef GRAPH_H
#define GRAPH_H

#include <vector>

struct Graph {
    int numNodes;
    int numEdges;
    std::vector<std::vector<int>> incoming;
    std::vector<int> outdegree;

    Graph(int n = 0) {
        numNodes = n;
        numEdges = 0;
        incoming.resize(n);
        outdegree.resize(n, 0);
    }
};

#endif