#include <iostream>
#include <fstream>
#include "../include/graph_reader.h"

Graph readGraphFromFile(const std::string& filename) {
    std::ifstream file(filename);

    if (!file.is_open()) {
        std::cerr << "Error: Could not open file " << filename << std::endl;
        return Graph();
    }

    int n, e;
    file >> n >> e;

    if (file.fail()) {
        std::cerr << "Error: Invalid graph file format." << std::endl;
        return Graph();
    }

    Graph graph(n);
    graph.numEdges = e;

    for (int i = 0; i < e; i++) {
        int u, v;
        file >> u >> v;

        if (file.fail()) {
            std::cerr << "Error: Invalid edge data in file." << std::endl;
            return Graph();
        }

        if (u >= 0 && u < n && v >= 0 && v < n) {
            graph.incoming[v].push_back(u);
            graph.outdegree[u]++;
        } else {
            std::cerr << "Warning: Skipping invalid edge " << u << " -> " << v << std::endl;
        }
    }

    file.close();
    return graph;
}