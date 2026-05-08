#ifndef PAGERANK_H
#define PAGERANK_H

#include <vector>
#include "graph.h"

class PageRank {
private:
    double dampingFactor;
    double epsilon;
    int maxIterations;

public:
    PageRank(double damping = 0.85, double eps = 1e-6, int maxIter = 100);
    std::vector<double> compute(const Graph& graph) const;
};

#endif