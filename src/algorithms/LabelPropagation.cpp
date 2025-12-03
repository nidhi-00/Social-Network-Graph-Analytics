#include "LabelPropagation.h"
#include <iostream>
#include <ctime>

// Main Label Propagation Algorithm
map<int, int> LabelPropagation::detectCommunities(const Graph& g, int maxIterations) {
    map<int, int> labels;
    vector<int> nodes = g.getAllNodes();
    
    // Initialize: Each node gets its own label (its ID)
    for(int node : nodes) {
        labels[node] = node;
    }
    
    srand(time(0));
    
    // Iterate until convergence or max iterations
    for(int iter = 0; iter < maxIterations; iter++) {
        bool changed = false;
        
        // Randomize node order,This ensures random tie-breaking and random visiting order, making results less biased.
        random_shuffle(nodes.begin(), nodes.end());
        
        // Update each node's label
        for(int node : nodes) {
            vector<int> neighbors = g.getNeighbors(node);
            
            if(neighbors.empty()) continue;
            
            // Collect neighbor labels
            vector<int> neighborLabels;
            for(int neighbor : neighbors) {
                neighborLabels.push_back(labels[neighbor]);
            }
            
            // Find most frequent label among neighbors
            int newLabel = getMostFrequentLabel(neighborLabels);
            
            // Update if changed
            if(newLabel != labels[node]) {
                labels[node] = newLabel;
                changed = true;
            }
        }
        
        // If no changes, algorithm converged
        if(!changed) {
            cout << "  Converged in " << iter + 1 << " iterations" << endl;
            break;
        }
    }
    
    return labels;
}

// Find most frequent label (with random tie-breaking)
int LabelPropagation::getMostFrequentLabel(const vector<int>& neighborLabels) {
    map<int, int> frequency;
    
    // Count frequencies
    for(int label : neighborLabels) {
        frequency[label]++;
    }
    
    // Find max frequency
    int maxFreq = 0;
    for(const auto& pair : frequency) {
        maxFreq = max(maxFreq, pair.second);
    }
    
    // Get all labels with max frequency
    vector<int> maxLabels;
    for(const auto& pair : frequency) {
        if(pair.second == maxFreq) {
            maxLabels.push_back(pair.first);
        }
    }
    
    // Random tie-breaking
    return maxLabels[rand() % maxLabels.size()];
}

// Count unique communities
int LabelPropagation::countCommunities(const map<int, int>& labels) {
    set<int> uniqueLabels;
    for(const auto& pair : labels) {
        uniqueLabels.insert(pair.second);
    }
    return uniqueLabels.size();
}

// Get nodes in each community
map<int, vector<int>> LabelPropagation::getCommunityNodes(const map<int, int>& labels) {
    map<int, vector<int>> communities;
    for(const auto& pair : labels) {
        communities[pair.second].push_back(pair.first);
    }
    return communities;
}

// Calculate modularity score
double LabelPropagation::calculateModularity(const Graph& g, const map<int, int>& labels) {
    int m = g.getNumEdges();
    if(m == 0) return 0.0;
    
    map<int, vector<int>> communities = getCommunityNodes(labels);
    double Q = 0.0;
    
    for(const auto& comm : communities) {
        int lc = 0; // edges within community
        int dc = 0; // sum of degrees in community
        
        for(int node : comm.second) {
            dc += g.getDegree(node);
            
            // Count internal edges
            for(int neighbor : g.getNeighbors(node)) {
                if(labels.at(node) == labels.at(neighbor)) {
                    lc++;
                }
            }
        }
        
        lc /= 2; // Each edge counted twice
        Q += (lc / (double)m) - pow(dc / (2.0 * m), 2);
    }
    
    return Q;
}