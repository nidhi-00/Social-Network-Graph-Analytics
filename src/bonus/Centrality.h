#ifndef CENTRALITY_H
#define CENTRALITY_H

#include "../core/Graph.h"
#include <vector>
#include <map>
#include <queue>
#include <stack>
#include <limits>
#include <iostream>

using namespace std;

class Centrality {
public:
    // Betweenness Centrality (Brandes' Algorithm)
    // O(nm) for unweighted, O(nm + n²log n) for weighted
    static map<int, double> betweennessCentrality(const Graph& g);
    
    // Closeness Centrality (Dijkstra-based for weighted graphs)
    static map<int, double> closenessCentrality(const Graph& g);
    
    // Degree Centrality (simple degree count)
    static map<int, double> degreeCentrality(const Graph& g);
    
    // Weighted Degree Centrality (strength = sum of weights)
    static map<int, double> strengthCentrality(const Graph& g);
    
    // Compare all centrality measures with correlation analysis
    static void compareAllMeasures(const Graph& g);
    
    // Compute correlation matrix between centrality measures
    static void computeCorrelationMatrix(const Graph& g);
    
    // Export all centrality measures to CSV
    static void exportAllCentralityCSV(const Graph& g, const string& filename);
    
    // Helper: Get top K nodes by score
    static vector<pair<int, double>> getTopNodes(const map<int, double>& scores, int k = 10);
    
    // Helper: Compute Pearson correlation coefficient
    static double pearsonCorrelation(const vector<double>& a, const vector<double>& b);

private:
    // Brandes' Algorithm for unweighted graphs (BFS-based)
    static void brandesIterationUnweighted(const Graph& g, int source, map<int, double>& betweenness);
    
    // Brandes' Algorithm for weighted graphs (Dijkstra-based)
    static void brandesIterationWeighted(const Graph& g, int source, map<int, double>& betweenness);
    
    // Helper: Convert map to aligned vector (preserves node order)
    static vector<double> mapToVector(const map<int, double>& m, const vector<int>& nodeOrder);
};

#endif