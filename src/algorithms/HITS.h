#ifndef HITS_H
#define HITS_H

#include "../core/Graph.h"
#include <vector>
#include <map>
#include <cmath>

using namespace std;

class HITS {
public:
    struct Scores {
        map<int, double> hub;
        map<int, double> authority;
    };
    
    // Main algorithm
    static Scores calculateScores(const Graph& g, int maxIterations = 100, double tolerance = 1e-6, bool useWeights = false);
    
    // Helper: Get top K nodes by score
    static vector<pair<int, double>> getTopNodes(const map<int, double>& scores, int k = 10);
    
    // Helper: Normalize scores
    static void normalize(map<int, double>& scores);
};

#endif