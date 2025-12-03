#ifndef KTRUSS_H
#define KTRUSS_H

#include "../core/Graph.h"
#include <vector>
#include <map>
#include <set>

using namespace std;

class KTruss {
public:
    // Main algorithm
    static Graph decompose(const Graph& g, int k);
    
    // Helper: Count triangles for an edge
    static int countTriangles(const Graph& g, int u, int v);
    
    // Helper: Get all edges
    static vector<pair<int,int>> getAllEdges(const Graph& g);
    
    // Helper: Find all k-trusses (for k=3 to max)
    static map<int, Graph> findAllTrusses(const Graph& g, int maxK = 10);
    
    // Stats
    static void printTrussStats(const Graph& truss, int k);
    // Extract connected components of the resulting k-truss
    static map<int,int> getTrussComponents(const Graph& truss);

};

#endif