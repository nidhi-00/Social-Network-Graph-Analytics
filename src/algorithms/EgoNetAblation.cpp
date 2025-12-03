#include "EgoNetAblation.h"
#include "EgoNet.h"
#include <iostream>
#include <algorithm>
#include <queue>
#include <stack>
#include <random>
#include <chrono>
#include <fstream>
#include <iomanip>

using namespace std;
using namespace std::chrono;

// Print result
void AblationResult::print() const {
    cout << "\n--- " << method << " ---" << endl;
    cout << "  Modularity Threshold: " << modularityThreshold << endl;
    cout << "  Max Depth: " << (maxDepth < 0 ? "unlimited" : to_string(maxDepth)) << endl;
    cout << "  Selection: " << selectionStrategy << endl;
    cout << "  Avg Network Size: " << avgNetworkSize << endl;
    cout << "  Avg Modularity: " << avgModularity << endl;
    cout << "  Avg Density: " << avgDensity << endl;
    cout << "  Execution Time: " << executionTime << " ms" << endl;
    cout << "  Networks Analyzed: " << numNetworks << endl;
}

// Baseline: Original implementation
set<int> EgoNetAblation::expandBaseline(const Graph& g, int ego, double modThreshold) {
    return EgoNet::expand(g, ego, modThreshold);
}

// Ablation 1: No modularity check (pure BFS with depth limit)
set<int> EgoNetAblation::expandNoModularity(const Graph& g, int ego, int maxDepth) {
    set<int> egoNet;
    egoNet.insert(ego);
    
    queue<pair<int, int>> toExplore; // <node, depth>
    set<int> visited;
    visited.insert(ego);
    
    for(int neighbor : g.getNeighbors(ego)) {
        toExplore.push({neighbor, 1});
    }
    
    while(!toExplore.empty()) {
        auto [node, depth] = toExplore.front();
        toExplore.pop();
        
        if(visited.find(node) != visited.end()) continue;
        visited.insert(node);
        
        if(depth > maxDepth) continue;
        
        egoNet.insert(node);
        
        // Add neighbors
        for(int neighbor : g.getNeighbors(node)) {
            if(visited.find(neighbor) == visited.end()) {
                toExplore.push({neighbor, depth + 1});
            }
        }
    }
    
    return egoNet;
}

// Helper for DFS
void EgoNetAblation::dfsExpand(const Graph& g, int node, set<int>& visited, 
                               set<int>& egoNet, double modThreshold, int depth, int maxDepth) {
    if(depth > maxDepth || visited.find(node) != visited.end()) return;
    
    visited.insert(node);
    
    // Check modularity before adding
    double delta = EgoNet::modularityDelta(g, egoNet, node);
    if(delta > modThreshold || egoNet.size() == 1) {
        egoNet.insert(node);
        
        // Recursively explore neighbors
        for(int neighbor : g.getNeighbors(node)) {
            dfsExpand(g, neighbor, visited, egoNet, modThreshold, depth + 1, maxDepth);
        }
    }
}

// Ablation 2: DFS-based expansion
set<int> EgoNetAblation::expandDFS(const Graph& g, int ego, double modThreshold, int maxDepth) {
    set<int> egoNet;
    egoNet.insert(ego);
    
    set<int> visited;
    visited.insert(ego);
    
    for(int neighbor : g.getNeighbors(ego)) {
        dfsExpand(g, neighbor, visited, egoNet, modThreshold, 1, maxDepth);
    }
    
    return egoNet;
}

// Ablation 3: Degree-based selection (select top-k highest degree neighbors)
set<int> EgoNetAblation::expandDegreeBased(const Graph& g, int ego, double modThreshold, int topK) {
    set<int> egoNet;
    egoNet.insert(ego);
    
    // Get all neighbors sorted by degree
    vector<pair<int, int>> candidates; // <node, degree>
    set<int> visited;
    visited.insert(ego);
    
    queue<int> toExplore;
    for(int neighbor : g.getNeighbors(ego)) {
        toExplore.push(neighbor);
    }
    
    while(!toExplore.empty()) {
        int node = toExplore.front();
        toExplore.pop();
        
        if(visited.find(node) != visited.end()) continue;
        visited.insert(node);
        
        candidates.push_back({node, g.getDegree(node)});
    }
    
    // Sort by degree (descending)
    sort(candidates.begin(), candidates.end(), 
         [](const pair<int,int>& a, const pair<int,int>& b) {
             return a.second > b.second;
         });
    
    // Add top-k nodes if they improve modularity
    int added = 0;
    for(const auto& [node, degree] : candidates) {
        if(added >= topK) break;
        
        double delta = EgoNet::modularityDelta(g, egoNet, node);
        if(delta > modThreshold) {
            egoNet.insert(node);
            added++;
            
            // Add this node's neighbors to candidates
            for(int neighbor : g.getNeighbors(node)) {
                if(visited.find(neighbor) == visited.end()) {
                    visited.insert(neighbor);
                    candidates.push_back({neighbor, g.getDegree(neighbor)});
                }
            }
        }
    }
    
    return egoNet;
}

// Ablation 4: Random walk expansion
set<int> EgoNetAblation::expandRandomWalk(const Graph& g, int ego, int steps, double alpha) {
    set<int> egoNet;
    egoNet.insert(ego);
    
    random_device rd;
    mt19937 gen(rd());
    
    int current = ego;
    
    for(int step = 0; step < steps; step++) {
        vector<int> neighbors = g.getNeighbors(current);
        if(neighbors.empty()) break;
        
        // With probability alpha, restart from ego
        uniform_real_distribution<> dis(0.0, 1.0);
        if(dis(gen) < alpha) {
            current = ego;
            continue;
        }
        
        // Random walk to neighbor
        uniform_int_distribution<> neighborDis(0, neighbors.size() - 1);
        current = neighbors[neighborDis(gen)];
        
        // Add to ego network
        egoNet.insert(current);
    }
    
    return egoNet;
}

// Ablation 5: Limited depth with modularity
set<int> EgoNetAblation::expandLimitedDepth(const Graph& g, int ego, double modThreshold, int maxDepth) {
    set<int> egoNet;
    egoNet.insert(ego);
    
    queue<pair<int, int>> toExplore; // <node, depth>
    set<int> visited;
    visited.insert(ego);
    
    for(int neighbor : g.getNeighbors(ego)) {
        toExplore.push({neighbor, 1});
    }
    
    while(!toExplore.empty()) {
        auto [candidate, depth] = toExplore.front();
        toExplore.pop();
        
        if(visited.find(candidate) != visited.end()) continue;
        visited.insert(candidate);
        
        if(depth > maxDepth) continue;
        
        // Check modularity
        double delta = EgoNet::modularityDelta(g, egoNet, candidate);
        if(delta > modThreshold) {
            egoNet.insert(candidate);
            
            // Add neighbors
            for(int neighbor : g.getNeighbors(candidate)) {
                if(visited.find(neighbor) == visited.end()) {
                    toExplore.push({neighbor, depth + 1});
                }
            }
        }
    }
    
    return egoNet;
}

// Calculate density
double EgoNetAblation::calculateDensity(const Graph& g, const set<int>& nodes) {
    if(nodes.size() <= 1) return 0.0;
    
    int edges = 0;
    for(int u : nodes) {
        for(int v : g.getNeighbors(u)) {
            if(nodes.find(v) != nodes.end() && u < v) {
                edges++;
            }
        }
    }
    
    int n = nodes.size();
    int maxEdges = n * (n - 1) / 2;
    return maxEdges > 0 ? (double)edges / maxEdges : 0.0;
}

// Run full ablation study
vector<AblationResult> EgoNetAblation::runAblationStudy(const Graph& g, int numSeeds) {
    vector<AblationResult> results;
    
    // Select seed nodes (highest degree)
    vector<int> allNodes = g.getAllNodes();
    sort(allNodes.begin(), allNodes.end(), 
         [&g](int a, int b) { return g.getDegree(a) > g.getDegree(b); });
    
    vector<int> seeds;
    for(int i = 0; i < min(numSeeds, (int)allNodes.size()); i++) {
        seeds.push_back(allNodes[i]);
    }
    
    cout << "\n╔════════════════════════════════════════════════════╗" << endl;
    cout << "║       EGO NETWORK EXPANSION - ABLATION STUDY       ║" << endl;
    cout << "╚════════════════════════════════════════════════════╝" << endl;
    cout << "\nTesting " << seeds.size() << " seed nodes..." << endl;
    
    // Test 1: Baseline (original with different thresholds)
    for(double threshold : {-0.01, 0.0, 0.01, 0.05}) {
        AblationResult result;
        result.method = "Baseline (BFS + Modularity)";
        result.modularityThreshold = threshold;
        result.maxDepth = -1;
        result.selectionStrategy = "Modularity-guided";
        result.numNetworks = seeds.size();
        
        double totalSize = 0, totalMod = 0, totalDensity = 0;
        auto start = high_resolution_clock::now();
        
        for(int ego : seeds) {
            set<int> net = expandBaseline(g, ego, threshold);
            totalSize += net.size();
            totalMod += EgoNet::calculateModularity(g, net);
            totalDensity += calculateDensity(g, net);
        }
        
        auto end = high_resolution_clock::now();
        result.executionTime = duration_cast<milliseconds>(end - start).count();
        result.avgNetworkSize = totalSize / seeds.size();
        result.avgModularity = totalMod / seeds.size();
        result.avgDensity = totalDensity / seeds.size();
        
        results.push_back(result);
    }
    
    // Test 2: No modularity (pure BFS with depth limits)
    for(int depth : {1, 2, 3, 5}) {
        AblationResult result;
        result.method = "No Modularity Check (Pure BFS)";
        result.modularityThreshold = 0.0;
        result.maxDepth = depth;
        result.selectionStrategy = "Breadth-first";
        result.numNetworks = seeds.size();
        
        double totalSize = 0, totalMod = 0, totalDensity = 0;
        auto start = high_resolution_clock::now();
        
        for(int ego : seeds) {
            set<int> net = expandNoModularity(g, ego, depth);
            totalSize += net.size();
            totalMod += EgoNet::calculateModularity(g, net);
            totalDensity += calculateDensity(g, net);
        }
        
        auto end = high_resolution_clock::now();
        result.executionTime = duration_cast<milliseconds>(end - start).count();
        result.avgNetworkSize = totalSize / seeds.size();
        result.avgModularity = totalMod / seeds.size();
        result.avgDensity = totalDensity / seeds.size();
        
        results.push_back(result);
    }
    
    // Test 3: DFS-based expansion
    for(int depth : {3, 5, 10}) {
        AblationResult result;
        result.method = "DFS-based Expansion";
        result.modularityThreshold = 0.0;
        result.maxDepth = depth;
        result.selectionStrategy = "Depth-first";
        result.numNetworks = seeds.size();
        
        double totalSize = 0, totalMod = 0, totalDensity = 0;
        auto start = high_resolution_clock::now();
        
        for(int ego : seeds) {
            set<int> net = expandDFS(g, ego, 0.0, depth);
            totalSize += net.size();
            totalMod += EgoNet::calculateModularity(g, net);
            totalDensity += calculateDensity(g, net);
        }
        
        auto end = high_resolution_clock::now();
        result.executionTime = duration_cast<milliseconds>(end - start).count();
        result.avgNetworkSize = totalSize / seeds.size();
        result.avgModularity = totalMod / seeds.size();
        result.avgDensity = totalDensity / seeds.size();
        
        results.push_back(result);
    }
    
    // Test 4: Degree-based selection
    for(int topK : {5, 10, 20}) {
        AblationResult result;
        result.method = "Degree-based Selection";
        result.modularityThreshold = 0.0;
        result.maxDepth = topK;
        result.selectionStrategy = "High-degree first";
        result.numNetworks = seeds.size();
        
        double totalSize = 0, totalMod = 0, totalDensity = 0;
        auto start = high_resolution_clock::now();
        
        for(int ego : seeds) {
            set<int> net = expandDegreeBased(g, ego, 0.0, topK);
            totalSize += net.size();
            totalMod += EgoNet::calculateModularity(g, net);
            totalDensity += calculateDensity(g, net);
        }
        
        auto end = high_resolution_clock::now();
        result.executionTime = duration_cast<milliseconds>(end - start).count();
        result.avgNetworkSize = totalSize / seeds.size();
        result.avgModularity = totalMod / seeds.size();
        result.avgDensity = totalDensity / seeds.size();
        
        results.push_back(result);
    }
    
    // Test 5: Random walk
    AblationResult result;
    result.method = "Random Walk Expansion";
    result.modularityThreshold = 0.0;
    result.maxDepth = 100;
    result.selectionStrategy = "Random walk (alpha=0.15)";
    result.numNetworks = seeds.size();
    
    double totalSize = 0, totalMod = 0, totalDensity = 0;
    auto start = high_resolution_clock::now();
    
    for(int ego : seeds) {
        set<int> net = expandRandomWalk(g, ego, 100, 0.15);
        totalSize += net.size();
        totalMod += EgoNet::calculateModularity(g, net);
        totalDensity += calculateDensity(g, net);
    }
    
    auto end = high_resolution_clock::now();
    result.executionTime = duration_cast<milliseconds>(end - start).count();
    result.avgNetworkSize = totalSize / seeds.size();
    result.avgModularity = totalMod / seeds.size();
    result.avgDensity = totalDensity / seeds.size();
    
    results.push_back(result);
    
    return results;
}

// Export to CSV
void EgoNetAblation::exportResultsCSV(const vector<AblationResult>& results, const string& filename) {
    ofstream file(filename);
    
    file << "Method,ModularityThreshold,MaxDepth,SelectionStrategy,";
    file << "AvgNetworkSize,AvgModularity,AvgDensity,ExecutionTime(ms),NumNetworks\n";
    
    for(const auto& result : results) {
        file << "\"" << result.method << "\",";
        file << result.modularityThreshold << ",";
        file << result.maxDepth << ",";
        file << "\"" << result.selectionStrategy << "\",";
        file << result.avgNetworkSize << ",";
        file << result.avgModularity << ",";
        file << result.avgDensity << ",";
        file << result.executionTime << ",";
        file << result.numNetworks << "\n";
    }
    
    file.close();
    cout << "\n✓ Results exported to " << filename << endl;
}

// Print comparison
void EgoNetAblation::printComparison(const vector<AblationResult>& results) {
    cout << "\n╔════════════════════════════════════════════════════╗" << endl;
    cout << "║            ABLATION STUDY RESULTS                  ║" << endl;
    cout << "╚════════════════════════════════════════════════════╝" << endl;
    
    for(const auto& result : results) {
        result.print();
    }
    
    // Find best by modularity
    auto bestMod = *max_element(results.begin(), results.end(),
        [](const AblationResult& a, const AblationResult& b) {
            return a.avgModularity < b.avgModularity;
        });
    
    // Find best by density
    auto bestDensity = *max_element(results.begin(), results.end(),
        [](const AblationResult& a, const AblationResult& b) {
            return a.avgDensity < b.avgDensity;
        });
    
    // Find fastest
    auto fastest = *min_element(results.begin(), results.end(),
        [](const AblationResult& a, const AblationResult& b) {
            return a.executionTime < b.executionTime;
        });
    
    cout << "\n╔════════════════════════════════════════════════════╗" << endl;
    cout << "║                 BEST PERFORMERS                    ║" << endl;
    cout << "╚════════════════════════════════════════════════════╝" << endl;
    
    cout << "\n🏆 Best Modularity: " << bestMod.method << endl;
    cout << "   Modularity: " << bestMod.avgModularity << endl;
    
    cout << "\n🏆 Best Density: " << bestDensity.method << endl;
    cout << "   Density: " << bestDensity.avgDensity << endl;
    
    cout << "\n🏆 Fastest: " << fastest.method << endl;
    cout << "   Time: " << fastest.executionTime << " ms" << endl;
}
