#include "EgoNet.h"
#include <iostream>
#include <algorithm>
#include <queue>

// Calculate modularity for a subset of nodes
double EgoNet::calculateModularity(const Graph& g, const set<int>& community) {
    if(community.size() <= 1) return 0.0;
    
    int m = g.getNumEdges();
    if(m == 0) return 0.0;
    
    int lc = 0;  // edges within community
    int dc = 0;  // sum of degrees in community
    
    for(int node : community) {
        dc += g.getDegree(node);
        
        // Count internal edges
        for(int neighbor : g.getNeighbors(node)) {
            if(community.find(neighbor) != community.end()) {
                lc++;
            }
        }
    }
    
    lc /= 2;  // Each edge counted twice
    
    double Q = (lc / (double)m) - pow(dc / (2.0 * m), 2);
    return Q;
}

// Calculate change in modularity if candidate is added
double EgoNet::modularityDelta(const Graph& g, const set<int>& community, int candidate) {
    double currentMod = calculateModularity(g, community);
    
    // Create temporary community with candidate
    set<int> tempCommunity = community;
    tempCommunity.insert(candidate);
    
    double newMod = calculateModularity(g, tempCommunity);
    
    return newMod - currentMod;
}

// Expand ego network from a seed node
set<int> EgoNet::expand(const Graph& g, int ego, double modularityThreshold) {
    set<int> egoNet;
    egoNet.insert(ego);
    
    set<int> visited;
    visited.insert(ego);
    
    queue<int> toExplore;
    
    // Add ego's immediate neighbors to exploration queue
    for(int neighbor : g.getNeighbors(ego)) {
        toExplore.push(neighbor);
    }
    
    int iteration = 0;
    
    while(!toExplore.empty() && iteration < 100) {
        int candidate = toExplore.front();
        toExplore.pop();
        
        if(visited.find(candidate) != visited.end()) continue;
        visited.insert(candidate);
        
        // Check if adding this node improves modularity
        double delta = modularityDelta(g, egoNet, candidate);
        
        if(delta > modularityThreshold) {
            egoNet.insert(candidate);
            
            // Add candidate's neighbors to exploration
            for(int neighbor : g.getNeighbors(candidate)) {
                if(visited.find(neighbor) == visited.end()) {
                    toExplore.push(neighbor);
                }
            }
        }
        
        iteration++;
    }
    
    return egoNet;
}

// Find ego networks for multiple seed nodes
map<int, set<int>> EgoNet::expandAll(const Graph& g, int maxNodes) {
    map<int, set<int>> egoNets;
    vector<int> nodes = g.getAllNodes();
    
    // Sort nodes by degree (descending) - high degree nodes first
    sort(nodes.begin(), nodes.end(), 
         [&g](int a, int b) { return g.getDegree(a) > g.getDegree(b); });
    
    int count = 0;
    for(int ego : nodes) {
        if(count >= maxNodes) break;
        
        cout << "\nExpanding ego network for node " << ego 
             << " (degree: " << g.getDegree(ego) << ")..." << endl;
        
        set<int> egoNet = expand(g, ego);
        egoNets[ego] = egoNet;
        
        printEgoNetStats(egoNet, ego);
        
        count++;
    }
    
    return egoNets;
}

// Print statistics
void EgoNet::printEgoNetStats(const set<int>& egoNet, int ego) {
    cout << "  Ego " << ego << " network: " << egoNet.size() << " nodes" << endl;
    
    // Calculate average degree within ego network
    // (would need Graph reference - simplified for now)
}