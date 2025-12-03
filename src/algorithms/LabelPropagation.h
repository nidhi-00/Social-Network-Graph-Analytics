#ifndef LABEL_PROPAGATION_H
#define LABEL_PROPAGATION_H

#include "../core/Graph.h"
#include <vector>
#include <map>
#include <set>
#include <algorithm>
#include <random>

using namespace std;

class LabelPropagation {
public:
    // Main algorithm
    static map<int, int> detectCommunities(const Graph& g, int maxIterations = 100);
    
    // Helper: Count communities
    static int countCommunities(const map<int, int>& labels);
    
    // Helper: Get nodes in each community
    static map<int, vector<int>> getCommunityNodes(const map<int, int>& labels);
    
    // Helper: Calculate modularity
    static double calculateModularity(const Graph& g, const map<int, int>& labels);
    
private:
    static int getMostFrequentLabel(const vector<int>& neighborLabels);
};

#endif