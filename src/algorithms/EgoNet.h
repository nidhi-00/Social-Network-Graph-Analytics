#ifndef EGONET_H
#define EGONET_H

#include "../core/Graph.h"
#include <vector>
#include <set>
#include <map>

using namespace std;

class EgoNet {
public:
    // Main algorithm - find ego network for one node
    static set<int> expand(const Graph& g, int ego, double modularityThreshold = 0.0);
    
    // Find ego networks for all nodes
    static map<int, set<int>> expandAll(const Graph& g, int maxNodes = 10);
    
    // Helper: Calculate modularity for a subgraph
    static double calculateModularity(const Graph& g, const set<int>& community);
    
    // Helper: Calculate modularity change if node is added
    static double modularityDelta(const Graph& g, const set<int>& community, int candidate);
    
    // Stats
    static void printEgoNetStats(const set<int>& egoNet, int ego);
};

#endif