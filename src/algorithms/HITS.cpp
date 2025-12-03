#include "HITS.h"
#include <iostream>
#include <algorithm>
#include <cmath>

using namespace std;

// Updated signature to match HITS.h (added bool useWeights)
HITS::Scores HITS::calculateScores(const Graph& g, int maxIterations, double tolerance, bool useWeights) {
    Scores scores;
    vector<int> nodes = g.getAllNodes();
    
    // Initialize all scores to 1.0
    for(int node : nodes) {
        scores.hub[node] = 1.0;
        scores.authority[node] = 1.0;
    }
    
    // Iterate until convergence
    for(int iter = 0; iter < maxIterations; iter++) {
        map<int, double> newAuth, newHub;
        
        // Initialize new scores to 0
        for(int node : nodes) {
            newAuth[node] = 0.0;
            newHub[node] = 0.0;
        }
        
        // === BRANCHING LOGIC FOR PERFORMANCE ===
        if (useWeights) {
            // [SLOW PATH] Weighted Analysis (Section 9)
            // Must look up edge weights in the map (O(log E))
            
            // Update Authority: auth(v) += hub(u) * weight(u->v)
            for(int node : nodes) {
                for(int neighbor : g.getNeighbors(node)) {
                    double weight = g.getEdgeWeight(node, neighbor);
                    newAuth[neighbor] += scores.hub[node] * weight;
                }
            }
            
            // Update Hub: hub(u) += auth(v) * weight(u->v)
            for(int node : nodes) {
                for(int neighbor : g.getNeighbors(node)) {
                    double weight = g.getEdgeWeight(node, neighbor);
                    newHub[node] += newAuth[neighbor] * weight;
                }
            }
            
        } else {
            // [FAST PATH] Ablation/Standard Analysis (Section 8)
            // Direct vector access, skips weight lookup (O(1))
            
            // Update Authority
            for(int node : nodes) {
                for(int neighbor : g.getNeighbors(node)) {
                    newAuth[neighbor] += scores.hub[node];
                }
            }
            
            // Update Hub
            for(int node : nodes) {
                for(int neighbor : g.getNeighbors(node)) {
                    newHub[node] += newAuth[neighbor];
                }
            }
        }
        
        // Normalize
        normalize(newAuth);
        normalize(newHub);
        
        // Check convergence
        double diff = 0.0;
        for(int node : nodes) {
            diff += abs(newAuth[node] - scores.authority[node]);
            diff += abs(newHub[node] - scores.hub[node]);
        }
        
        scores.authority = newAuth;
        scores.hub = newHub;
        
        if(diff < tolerance) {
            // cout << "  Converged in " << iter + 1 << " iterations" << endl;
            break;
        }
    }
    
    return scores;
}

void HITS::normalize(map<int, double>& scores) {
    double sum = 0.0;
    
    // Calculate sum of squares
    for(const auto& pair : scores) {
        sum += pair.second * pair.second;
    }
    
    // Normalize
    double norm = sqrt(sum);
    if(norm > 0) {
        for(auto& pair : scores) {
            pair.second /= norm;
        }
    }
}

vector<pair<int, double>> HITS::getTopNodes(const map<int, double>& scores, int k) {
    vector<pair<int, double>> result;
    
    for(const auto& pair : scores) {
        result.push_back(pair);
    }
    
    // Sort by score (descending)
    sort(result.begin(), result.end(), 
         [](const pair<int, double>& a, const pair<int, double>& b) {
             return a.second > b.second;
         });
    
    // Return top k
    if(result.size() > k) {
        result.resize(k);
    }
    
    return result;
}