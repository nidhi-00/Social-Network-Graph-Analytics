#include "KTruss.h"
#include <iostream>
#include <algorithm>
#include <queue>


// Count triangles that include edge (u,v)
int KTruss::countTriangles(const Graph& g, int u, int v) {
    int triangles = 0;
    
    vector<int> neighborsU = g.getNeighbors(u);
    vector<int> neighborsV = g.getNeighbors(v);
    
    // Convert to set for faster lookup
    set<int> setU(neighborsU.begin(), neighborsU.end());
    
    // Count common neighbors (forms triangles)
    for(int w : neighborsV) {
        if(w != u && setU.find(w) != setU.end()) {
            triangles++;
        }
    }
    
    return triangles;
}

// Get all edges in graph
vector<pair<int,int>> KTruss::getAllEdges(const Graph& g) {
    vector<pair<int,int>> edges;
    set<pair<int,int>> seen;
    
    vector<int> nodes = g.getAllNodes();
    for(int u : nodes) {
        for(int v : g.getNeighbors(u)) {
            pair<int,int> edge = {min(u,v), max(u,v)};
            if(seen.find(edge) == seen.end()) {
                edges.push_back(edge);
                seen.insert(edge);
            }
        }
    }
    
    return edges;
}

// Find k-truss decomposition
Graph KTruss::decompose(const Graph& g, int k) {
    if(k < 3) {
        cout << "  Warning: k must be >= 3. Using k=3." << endl;
        k = 3;
    }
    
    // Create a copy of the graph
    Graph truss = g;
    int minTriangles = k - 2;
    
    bool changed = true;
    int iteration = 0;
    
    while(changed) {
        changed = false;
        iteration++;
        
        // Get current edges
        vector<pair<int,int>> edges = getAllEdges(truss);
        
        // Find edges to remove
        vector<pair<int,int>> toRemove;
        
        for(const auto& edge : edges) {
            int u = edge.first;
            int v = edge.second;
            
            int triangleCount = countTriangles(truss, u, v);
            
            if(triangleCount < minTriangles) {
                toRemove.push_back(edge);
                changed = true;
            }
        }
        
        // Remove edges
        for(const auto& edge : toRemove) {
            truss.removeEdge(edge.first, edge.second);
        }
        
        if(changed) {
            cout << "  Iteration " << iteration << ": Removed " 
                 << toRemove.size() << " edges" << endl;
        }
    }
    
    cout << "  Converged in " << iteration << " iterations" << endl;
    
    return truss;
}

// Find all k-trusses from k=3 to maxK
map<int, Graph> KTruss::findAllTrusses(const Graph& g, int maxK) {
    map<int, Graph> trusses;
    
    for(int k = 3; k <= maxK; k++) {
        cout << "\nFinding " << k << "-truss..." << endl;
        Graph truss = decompose(g, k);
        
        if(truss.getNumEdges() > 0) {
            trusses[k] = truss;
            printTrussStats(truss, k);
        } else {
            cout << "  No " << k << "-truss found (graph too sparse)" << endl;
            break;
        }
    }
    
    return trusses;
}

// Print statistics
void KTruss::printTrussStats(const Graph& truss, int k) {
    int nodes = truss.getNumNodes();
    int edges = truss.getNumEdges();
    
    // Count nodes with at least one edge
    int activeNodes = 0;
    for(int i = 0; i < nodes; i++) {
        if(truss.getDegree(i) > 0) {
            activeNodes++;
        }
    }
    
    cout << "  " << k << "-truss: " << activeNodes << " nodes, " 
         << edges << " edges" << endl;
    
    if(edges > 0) {
        double density = (2.0 * edges) / (activeNodes * (activeNodes - 1));
        cout << "  Density: " << density << endl;
    }
    
}
// -------------------------------------------------------------------
// Extract connected components from the resulting k-truss subgraph
// -------------------------------------------------------------------
map<int,int> KTruss::getTrussComponents(const Graph& truss) {
    map<int,int> comp;
    set<int> visited;
    int componentId = 0;

    vector<int> nodes = truss.getAllNodes();

    for (int start : nodes) {
        // Only consider nodes with degree > 0 (part of truss)
        if (truss.getDegree(start) == 0) continue;
        if (visited.count(start)) continue;

        // BFS for component
        queue<int> q;
        q.push(start);
        visited.insert(start);
        comp[start] = componentId;

        while (!q.empty()) {
            int u = q.front(); q.pop();
            for (int v : truss.getNeighbors(u)) {
                if (visited.count(v) == 0 && truss.getDegree(v) > 0) {
                    visited.insert(v);
                    comp[v] = componentId;
                    q.push(v);
                }
            }
        }

        componentId++;
    }

    return comp;
}
