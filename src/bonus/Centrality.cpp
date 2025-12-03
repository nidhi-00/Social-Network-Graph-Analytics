#include "Centrality.h"
#include <algorithm>
#include <stack>
#include <queue>
#include <chrono>
#include <iomanip>
#include <limits>
#include <cmath>
#include <fstream>

// ============================================
// BETWEENNESS CENTRALITY - BRANDES' ALGORITHM
// ============================================

map<int, double> Centrality::betweennessCentrality(const Graph& g) {
    map<int, double> betweenness;
    vector<int> nodes = g.getAllNodes();
    
    // Initialize all betweenness scores to 0
    for(int node : nodes) {
        betweenness[node] = 0.0;
    }
    
    // Check if graph is weighted - use appropriate algorithm
    bool isWeighted = false;
    for(int node : nodes) {
        for(int neighbor : g.getNeighbors(node)) {
            if(g.getEdgeWeight(node, neighbor) != 1.0) {
                isWeighted = true;
                break;
            }
        }
        if(isWeighted) break;
    }
    
    // Run appropriate Brandes' algorithm for each source node
    for(int source : nodes) {
        if(isWeighted) {
            brandesIterationWeighted(g, source, betweenness);
        } else {
            brandesIterationUnweighted(g, source, betweenness);
        }
    }
    
    // Normalize for undirected graphs (divide by 2)
    for(auto& pair : betweenness) {
        pair.second /= 2.0;
    }
    
    return betweenness;
}

// Brandes' Algorithm - UNWEIGHTED (BFS-based) - O(m) per source
void Centrality::brandesIterationUnweighted(const Graph& g, int source, map<int, double>& betweenness) {
    vector<int> nodes = g.getAllNodes();
    
    // Step 1: Initialize data structures
    stack<int> S;  // Stack of nodes in order of non-increasing distance from source
    map<int, vector<int>> P;  // Predecessors on shortest paths
    map<int, int> sigma;      // Number of shortest paths from source to each node
    map<int, int> dist;       // Distance from source
    map<int, double> delta;   // Dependency of source on each node
    
    // Initialize
    for(int w : nodes) {
        P[w] = vector<int>();
        sigma[w] = 0;
        dist[w] = -1;
        delta[w] = 0.0;
    }
    
    sigma[source] = 1;
    dist[source] = 0;
    
    // Step 2: BFS to find shortest paths
    queue<int> Q;
    Q.push(source);
    
    while(!Q.empty()) {
        int v = Q.front();
        Q.pop();
        S.push(v);  // Push to stack for later processing
        
        // For each neighbor of v
        for(int w : g.getNeighbors(v)) {
            // First time we see w?
            if(dist[w] < 0) {
                dist[w] = dist[v] + 1;
                Q.push(w);
            }
            
            // Shortest path to w via v?
            if(dist[w] == dist[v] + 1) {
                sigma[w] += sigma[v];
                P[w].push_back(v);
            }
        }
    }
    
    // Step 3: Accumulation - back-propagation of dependencies
    while(!S.empty()) {
        int w = S.top();
        S.pop();
        
        // For each predecessor of w on shortest paths from source
        for(int v : P[w]) {
            delta[v] += (sigma[v] / (double)sigma[w]) * (1.0 + delta[w]);
        }
        
        // Add to betweenness (exclude source node)
        if(w != source) {
            betweenness[w] += delta[w];
        }
    }
}

// Brandes' Algorithm - WEIGHTED (Dijkstra-based) - O(m + n log n) per source
void Centrality::brandesIterationWeighted(const Graph& g, int source, map<int, double>& betweenness) {
    vector<int> nodes = g.getAllNodes();
    
    // Data structures
    stack<int> S;  // Stack of nodes in order of non-increasing distance
    map<int, vector<int>> P;  // Predecessors on shortest paths
    map<int, double> sigma;   // Number of shortest paths from source
    map<int, double> dist;    // Distance from source
    map<int, double> delta;   // Dependency
    
    // Initialize
    for(int w : nodes) {
        P[w] = vector<int>();
        sigma[w] = 0.0;
        dist[w] = numeric_limits<double>::infinity();
        delta[w] = 0.0;
    }
    
    sigma[source] = 1.0;
    dist[source] = 0.0;
    
    // Priority queue for Dijkstra: (distance, node)
    priority_queue<pair<double, int>, vector<pair<double, int>>, greater<pair<double, int>>> PQ;
    PQ.push({0.0, source});
    
    // Dijkstra's algorithm to find shortest paths
    while(!PQ.empty()) {
        auto [d, v] = PQ.top();
        PQ.pop();
        
        // If we've already processed this node with a shorter distance, skip
        if(d > dist[v]) continue;
        
        S.push(v);  // Add to stack in order of increasing distance
        
        // Explore neighbors
        for(int w : g.getNeighbors(v)) {
            double weight = g.getEdgeWeight(v, w);
            double alt = dist[v] + weight;
            
            // Found a shorter path to w
            if(alt < dist[w]) {
                dist[w] = alt;
                PQ.push({alt, w});
                sigma[w] = 0.0;
                P[w].clear();
            }
            
            // Found a path with same length
            if(abs(alt - dist[w]) < 1e-9) {  // Use epsilon for floating point comparison
                sigma[w] += sigma[v];
                P[w].push_back(v);
            }
        }
    }
    
    // Accumulation - back-propagation of dependencies
    while(!S.empty()) {
        int w = S.top();
        S.pop();
        
        for(int v : P[w]) {
            if(sigma[w] > 0) {
                delta[v] += (sigma[v] / sigma[w]) * (1.0 + delta[w]);
            }
        }
        
        if(w != source) {
            betweenness[w] += delta[w];
        }
    }
}

// ============================================
// CLOSENESS CENTRALITY
// ============================================

map<int, double> Centrality::closenessCentrality(const Graph& g) {
    map<int, double> closeness;
    vector<int> nodes = g.getAllNodes();
    
    // Check if graph is weighted
    bool isWeighted = false;
    for(int node : nodes) {
        for(int neighbor : g.getNeighbors(node)) {
            if(g.getEdgeWeight(node, neighbor) != 1.0) {
                isWeighted = true;
                break;
            }
        }
        if(isWeighted) break;
    }
    
    for(int source : nodes) {
        if(isWeighted) {
            // Use Dijkstra for weighted graphs
            map<int, double> distance;
            priority_queue<pair<double, int>, vector<pair<double, int>>, greater<pair<double, int>>> pq;
            
            // Initialize
            for(int node : nodes) {
                distance[node] = numeric_limits<double>::infinity();
            }
            
            distance[source] = 0.0;
            pq.push({0.0, source});
            
            // Dijkstra
            while(!pq.empty()) {
                auto [dist, current] = pq.top();
                pq.pop();
                
                if(dist > distance[current]) continue;
                
                for(int neighbor : g.getNeighbors(current)) {
                    double weight = g.getEdgeWeight(current, neighbor);
                    double newDist = distance[current] + weight;
                    
                    if(newDist < distance[neighbor]) {
                        distance[neighbor] = newDist;
                        pq.push({newDist, neighbor});
                    }
                }
            }
            
            // Calculate weighted closeness: 1 / sum(weighted distances)
            double totalDistance = 0.0;
            int reachableNodes = 0;
            
            for(int node : nodes) {
                if(node != source && distance[node] != numeric_limits<double>::infinity()) {
                    totalDistance += distance[node];
                    reachableNodes++;
                }
            }
            
            // Closeness = (n-1) / sum(distances)
            if(reachableNodes > 0 && totalDistance > 0) {
                closeness[source] = reachableNodes / totalDistance;
            } else {
                closeness[source] = 0.0;
            }
            
        } else {
            // Use BFS for unweighted graphs
            map<int, int> distance;
            queue<int> q;
            
            // Initialize
            for(int node : nodes) {
                distance[node] = -1;
            }
            
            q.push(source);
            distance[source] = 0;
            
            // BFS
            while(!q.empty()) {
                int current = q.front();
                q.pop();
                
                for(int neighbor : g.getNeighbors(current)) {
                    if(distance[neighbor] == -1) {
                        distance[neighbor] = distance[current] + 1;
                        q.push(neighbor);
                    }
                }
            }
            
            // Calculate closeness: 1 / (average distance)
            double totalDistance = 0.0;
            int reachableNodes = 0;
            
            for(int node : nodes) {
                if(node != source && distance[node] != -1) {
                    totalDistance += distance[node];
                    reachableNodes++;
                }
            }
            
            // Closeness = (n-1) / sum(distances)
            if(reachableNodes > 0 && totalDistance > 0) {
                closeness[source] = reachableNodes / totalDistance;
            } else {
                closeness[source] = 0.0;
            }
        }
    }
    
    return closeness;
}

// ============================================
// DEGREE CENTRALITY
// ============================================

map<int, double> Centrality::degreeCentrality(const Graph& g) {
    map<int, double> degree;
    vector<int> nodes = g.getAllNodes();
    
    for(int node : nodes) {
        degree[node] = (double)g.getDegree(node);
    }
    
    return degree;
}

// ============================================
// STRENGTH CENTRALITY (Weighted Degree)
// ============================================

map<int, double> Centrality::strengthCentrality(const Graph& g) {
    map<int, double> strength;
    vector<int> nodes = g.getAllNodes();
    
    for(int node : nodes) {
        double totalWeight = 0.0;
        for(int neighbor : g.getNeighbors(node)) {
            totalWeight += g.getEdgeWeight(node, neighbor);
        }
        strength[node] = totalWeight;
    }
    
    return strength;
}

// ============================================
// PEARSON CORRELATION
// ============================================

double Centrality::pearsonCorrelation(const vector<double>& a, const vector<double>& b) {
    if(a.size() != b.size() || a.empty()) {
        return numeric_limits<double>::quiet_NaN();
    }
    
    int n = a.size();
    
    // Calculate means
    double mean_a = 0.0, mean_b = 0.0;
    for(int i = 0; i < n; i++) {
        mean_a += a[i];
        mean_b += b[i];
    }
    mean_a /= n;
    mean_b /= n;
    
    // Calculate covariance and standard deviations
    double cov = 0.0, var_a = 0.0, var_b = 0.0;
    for(int i = 0; i < n; i++) {
        double da = a[i] - mean_a;
        double db = b[i] - mean_b;
        cov += da * db;
        var_a += da * da;
        var_b += db * db;
    }
    
    // Check for zero variance
    if(var_a == 0.0 || var_b == 0.0) {
        return numeric_limits<double>::quiet_NaN();
    }
    
    double std_a = sqrt(var_a);
    double std_b = sqrt(var_b);
    
    return cov / (std_a * std_b);
}

// ============================================
// HELPER: MAP TO VECTOR
// ============================================

vector<double> Centrality::mapToVector(const map<int, double>& m, const vector<int>& nodeOrder) {
    vector<double> result;
    for(int node : nodeOrder) {
        auto it = m.find(node);
        if(it != m.end()) {
            result.push_back(it->second);
        } else {
            result.push_back(0.0);
        }
    }
    return result;
}

// ============================================
// CORRELATION MATRIX
// ============================================

void Centrality::computeCorrelationMatrix(const Graph& g) {
    vector<int> nodes = g.getAllNodes();
    
    cout << "\n╔═══════════════════════════════════════════╗" << endl;
    cout << "║    CENTRALITY CORRELATION MATRIX          ║" << endl;
    cout << "╚═══════════════════════════════════════════╝" << endl;
    
    cout << "\nCalculating centrality measures..." << endl;
    
    // Calculate all centralities
    auto degree = degreeCentrality(g);
    auto closeness = closenessCentrality(g);
    auto betweenness = betweennessCentrality(g);
    
    // Convert to vectors (aligned by node order)
    vector<double> vec_degree = mapToVector(degree, nodes);
    vector<double> vec_closeness = mapToVector(closeness, nodes);
    vector<double> vec_betweenness = mapToVector(betweenness, nodes);
    
    // Compute correlations
    double corr_deg_close = pearsonCorrelation(vec_degree, vec_closeness);
    double corr_deg_bet = pearsonCorrelation(vec_degree, vec_betweenness);
    double corr_close_bet = pearsonCorrelation(vec_closeness, vec_betweenness);
    
    // Print results
    cout << "\n" << string(47, '=') << endl;
    cout << "Degree vs Closeness:      " << showpos << fixed << setprecision(2) << corr_deg_close << noshowpos << endl;
    cout << "Degree vs Betweenness:    " << showpos << fixed << setprecision(2) << corr_deg_bet << noshowpos << endl;
    cout << "Closeness vs Betweenness: " << showpos << fixed << setprecision(2) << corr_close_bet << noshowpos << endl;
    cout << string(47, '=') << endl;
}

// ============================================
// EXPORT ALL CENTRALITIES TO CSV
// ============================================

void Centrality::exportAllCentralityCSV(const Graph& g, const string& filename) {
    vector<int> nodes = g.getAllNodes();
    
    // Calculate all measures
    auto degree = degreeCentrality(g);
    auto closeness = closenessCentrality(g);
    auto betweenness = betweennessCentrality(g);
    auto strength = strengthCentrality(g);
    
    // Write to CSV
    ofstream file(filename);
    file << "node,degree,closeness,betweenness,strength\n";
    
    for(int node : nodes) {
        file << node << ","
             << fixed << setprecision(0) << degree[node] << ","
             << fixed << setprecision(4) << closeness[node] << ","
             << fixed << setprecision(4) << betweenness[node] << ","
             << fixed << setprecision(4) << strength[node] << "\n";
    }
    
    file.close();
    cout << "\n✓ All centrality measures exported to " << filename << endl;
}

// ============================================
// COMPARISON & UTILITIES
// ============================================

vector<pair<int, double>> Centrality::getTopNodes(const map<int, double>& scores, int k) {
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

void Centrality::compareAllMeasures(const Graph& g) {
    cout << "\n╔════════════════════════════════════════════════════╗" << endl;
    cout << "║         CENTRALITY COMPARISON (BRANDES)            ║" << endl;
    cout << "╚════════════════════════════════════════════════════╝" << endl;
    
    int n = g.getNumNodes();
    int m = g.getNumEdges();
    
    // Check if weighted
    bool isWeighted = false;
    vector<int> nodes = g.getAllNodes();
    for(int node : nodes) {
        for(int neighbor : g.getNeighbors(node)) {
            if(g.getEdgeWeight(node, neighbor) != 1.0) {
                isWeighted = true;
                break;
            }
        }
        if(isWeighted) break;
    }
    
    cout << "\nGraph: " << n << " nodes, " << m << " edges" << endl;
    cout << "Type: " << (isWeighted ? "WEIGHTED" : "UNWEIGHTED") << endl;
    
    if(isWeighted) {
        cout << "Algorithm: Dijkstra-based Brandes' - O(nm + n²log n)" << endl;
    } else {
        cout << "Algorithm: BFS-based Brandes' - O(nm) = O(" << (long long)n*m << ")" << endl;
    }
    
    // Calculate all measures
    cout << "\nCalculating Betweenness Centrality (Brandes' Algorithm)..." << endl;
    auto start = chrono::high_resolution_clock::now();
    auto betweenness = betweennessCentrality(g);
    auto end = chrono::high_resolution_clock::now();
    auto betweenness_time = chrono::duration_cast<chrono::milliseconds>(end - start).count();
    
    cout << "Calculating Closeness Centrality..." << endl;
    start = chrono::high_resolution_clock::now();
    auto closeness = closenessCentrality(g);
    end = chrono::high_resolution_clock::now();
    auto closeness_time = chrono::duration_cast<chrono::milliseconds>(end - start).count();
    
    // Display results
    cout << "\n╔════════════════════════════════════════════════════╗" << endl;
    cout << "║     BETWEENNESS CENTRALITY (Bridge Nodes)          ║" << endl;
    cout << "╚════════════════════════════════════════════════════╝" << endl;
    cout << "Time: " << betweenness_time << " ms" << endl;
    cout << "Identifies nodes that act as bridges between communities\n" << endl;
    
    auto topBetweenness = getTopNodes(betweenness, 10);
    for(size_t i = 0; i < topBetweenness.size(); i++) {
        cout << "  " << (i+1) << ". Node " << setw(4) << topBetweenness[i].first 
             << " (score: " << fixed << setprecision(4) << topBetweenness[i].second << ")" << endl;
    }
    
    cout << "\n╔════════════════════════════════════════════════════╗" << endl;
    cout << "║      CLOSENESS CENTRALITY (Central Nodes)          ║" << endl;
    cout << "╚════════════════════════════════════════════════════╝" << endl;
    cout << "Time: " << closeness_time << " ms" << endl;
    cout << "Identifies nodes closest to all others (information spreaders)\n" << endl;
    
    auto topCloseness = getTopNodes(closeness, 10);
    for(size_t i = 0; i < topCloseness.size(); i++) {
        cout << "  " << (i+1) << ". Node " << setw(4) << topCloseness[i].first 
             << " (score: " << fixed << setprecision(4) << topCloseness[i].second << ")" << endl;
    }
    
    cout << "\n╔════════════════════════════════════════════════════╗" << endl;
    cout << "║              PERFORMANCE SUMMARY                   ║" << endl;
    cout << "╚════════════════════════════════════════════════════╝" << endl;
    cout << "Total computation time: " << (betweenness_time + closeness_time) << " ms" << endl;
    cout << "Betweenness: " << betweenness_time << " ms (Brandes' O(nm) algorithm)" << endl;
    cout << "Closeness:   " << closeness_time << " ms (BFS from each node)" << endl;
    
    // Add correlation analysis
    cout << "\n╔═══════════════════════════════════════════╗" << endl;
    cout << "║    CENTRALITY CORRELATION MATRIX          ║" << endl;
    cout << "╚═══════════════════════════════════════════╝" << endl;
    
    cout << "\nCalculating degree centrality..." << endl;
    auto degree = degreeCentrality(g);
    
    // Convert to vectors for correlation
    vector<double> vec_degree = mapToVector(degree, nodes);
    vector<double> vec_closeness = mapToVector(closeness, nodes);
    vector<double> vec_betweenness = mapToVector(betweenness, nodes);
    
    // Compute correlations
    double corr_deg_close = pearsonCorrelation(vec_degree, vec_closeness);
    double corr_deg_bet = pearsonCorrelation(vec_degree, vec_betweenness);
    double corr_close_bet = pearsonCorrelation(vec_closeness, vec_betweenness);
    
    // Print correlation results
    cout << "\n" << string(47, '=') << endl;
    cout << "Degree vs Closeness:      " << showpos << fixed << setprecision(2) << corr_deg_close << noshowpos << endl;
    cout << "Degree vs Betweenness:    " << showpos << fixed << setprecision(2) << corr_deg_bet << noshowpos << endl;
    cout << "Closeness vs Betweenness: " << showpos << fixed << setprecision(2) << corr_close_bet << noshowpos << endl;
    cout << string(47, '=') << endl;
}