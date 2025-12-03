#ifndef CORE_ALGORITHMS_H
#define CORE_ALGORITHMS_H

#include "../core/Graph.h"
#include <vector>
#include <queue>
#include <stack>
#include <map>
#include <set>
#include <chrono>

using namespace std;

class CoreAlgorithms {
public:
    // Connected Components using BFS
    static map<int, int> BFS_Components(const Graph& g);
    
    // Connected Components using DFS
    static map<int, int> DFS_Components(const Graph& g);
    
    // Connected Components using Union-Find (DSU)
    static map<int, int> DSU_Components(const Graph& g);
    
    // Helper: Count number of components
    static int countComponents(const map<int, int>& componentMap);
    
    // Helper: Get nodes in each component
    static map<int, vector<int>> getComponentNodes(const map<int, int>& componentMap);
    
    // BFS from a single source
    static map<int, int> BFS(const Graph& g, int source);
    
    // DFS from a single source
    static void DFS_Helper(const Graph& g, int node, set<int>& visited, int componentId, map<int, int>& components);
    
    // Performance comparison
    static void compareAlgorithms(const Graph& g);
};

// Union-Find (Disjoint Set Union) Data Structure
class DSU {
private:
    map<int, int> parent;
    map<int, int> rank;
    
public:
    DSU(const vector<int>& nodes);
    int find(int x);
    void unite(int x, int y);
    bool connected(int x, int y);
};

#endif