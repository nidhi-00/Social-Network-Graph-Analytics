#ifndef EGONET_ABLATION_H
#define EGONET_ABLATION_H

#include "../core/Graph.h"
#include "EgoNet.h"
#include <vector>
#include <set>
#include <map>
#include <string>

using namespace std;

struct AblationResult {
    string method;
    double modularityThreshold;
    int maxDepth;
    string selectionStrategy;
    
    // Results
    double avgNetworkSize;
    double avgModularity;
    double avgDensity;
    double executionTime;
    int numNetworks;
    
    void print() const;
};

class EgoNetAblation {
public:
    // Baseline: Original EgoNet expansion
    static set<int> expandBaseline(const Graph& g, int ego, double modThreshold);
    
    // Ablation 1: Without modularity check (pure BFS)
    static set<int> expandNoModularity(const Graph& g, int ego, int maxDepth);
    
    // Ablation 2: DFS-based expansion instead of BFS
    static set<int> expandDFS(const Graph& g, int ego, double modThreshold, int maxDepth);
    
    // Ablation 3: Degree-based neighbor selection
    static set<int> expandDegreeBased(const Graph& g, int ego, double modThreshold, int topK);
    
    // Ablation 4: Random walk expansion
    static set<int> expandRandomWalk(const Graph& g, int ego, int steps, double alpha);
    
    // Ablation 5: Limited depth expansion
    static set<int> expandLimitedDepth(const Graph& g, int ego, double modThreshold, int maxDepth);
    
    // Run full ablation study
    static vector<AblationResult> runAblationStudy(const Graph& g, int numSeeds = 10);
    
    // Export results
    static void exportResultsCSV(const vector<AblationResult>& results, const string& filename);
    static void printComparison(const vector<AblationResult>& results);
    
private:
    // Helper: Calculate network density
    static double calculateDensity(const Graph& g, const set<int>& nodes);
    
    // Helper: DFS recursive
    static void dfsExpand(const Graph& g, int node, set<int>& visited, 
                         set<int>& egoNet, double modThreshold, int depth, int maxDepth);
};

#endif
