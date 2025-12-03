#ifndef CLIQUE_PERCOLATION_H
#define CLIQUE_PERCOLATION_H

#include <vector>
#include <unordered_map>
#include <unordered_set>
#include <set>
#include <string>
#include "../core/Graph.h"

class CliquePercolation {
public:
    // Main driver function
    static std::unordered_map<int, std::set<int>> detectCommunities(const Graph &g, int k);

private:
    static void findCliquesRecursive(
        const Graph &g,
        std::set<int> potentialClique,
        std::set<int> remainingNodes,
        std::set<int> skipNodes,
        int k,
        std::vector<std::set<int>> &cliques);

    static bool shareKMinusOne(const std::set<int> &a, const std::set<int> &b, int k);
};

#endif