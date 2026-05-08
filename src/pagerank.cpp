#include <iostream>
#include <cmath>
#include "../include/pagerank.h"

PageRank::PageRank(double damping, double eps, int maxIter) {
    dampingFactor = damping;
    epsilon = eps;
    maxIterations = maxIter;
}

std::vector<double> PageRank::compute(const Graph& graph) const {
    int n = graph.numNodes;

    std::vector<double> rank(n, 1.0 / n);
    std::vector<double> newRank(n, 0.0);

    for (int iter = 0; iter < maxIterations; iter++) {
        double danglingSum = 0.0;

        for (int i = 0; i < n; i++) {
            if (graph.outdegree[i] == 0) {
                danglingSum += rank[i];
            }
        }

        for (int v = 0; v < n; v++) {
            newRank[v] = (1.0 - dampingFactor) / n;
            newRank[v] += dampingFactor * danglingSum / n;

            for (int u : graph.incoming[v]) {
                newRank[v] += dampingFactor * rank[u] / graph.outdegree[u];
            }
        }

        double diff = 0.0;
        for (int i = 0; i < n; i++) {
            diff += std::fabs(newRank[i] - rank[i]);
        }

        rank = newRank;

        if (diff < epsilon) {
            std::cout << "Converged after " << iter + 1 << " iterations." << std::endl;
            break;
        }
    }

    return rank;
}