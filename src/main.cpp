#include <iostream>
#include <iomanip>
#include <vector>
#include <algorithm>
#include "../include/graph_reader.h"
#include "../include/pagerank.h"

int main() {
    Graph graph = readGraphFromFile("data/first.txt");

    if (graph.numNodes == 0) {
        std::cerr << "Error: Graph is empty or invalid." << std::endl;
        return 1;
    }

    PageRank pagerank;
    std::vector<double> ranks = pagerank.compute(graph);

    std::vector<std::pair<double, int>> rankedNodes;
    for (int i = 0; i < graph.numNodes; i++) {
        rankedNodes.push_back(std::make_pair(ranks[i], i));
    }

    std::sort(rankedNodes.rbegin(), rankedNodes.rend());

    std::cout << std::fixed << std::setprecision(6);
    std::cout << "\nFinal PageRank Results:\n";

    for (const auto& entry : rankedNodes) {
        std::cout << "Node " << entry.second << ": " << entry.first << std::endl;
    }

    return 0;
}