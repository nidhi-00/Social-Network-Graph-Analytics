#include "CoreAlgorithms.h"
#include <iostream>

// BFS Connected Components
map<int, int> CoreAlgorithms::BFS_Components(const Graph& g) {
    map<int, int> components;
    set<int> visited;
    int componentId = 0;
    
    vector<int> nodes = g.getAllNodes();
    
    for(int start : nodes) {
        if(visited.find(start) != visited.end()) continue;
        
        // BFS from this node
        queue<int> q;
        q.push(start);
        visited.insert(start);
        components[start] = componentId;
        
        while(!q.empty()) {
            int node = q.front();
            q.pop();
            
            for(int neighbor : g.getNeighbors(node)) {
                if(visited.find(neighbor) == visited.end()) {
                    visited.insert(neighbor);
                    components[neighbor] = componentId;
                    q.push(neighbor);
                }
            }
        }
        
        componentId++;
    }
    
    return components;
}

// DFS Helper
void CoreAlgorithms::DFS_Helper(const Graph& g, int node, set<int>& visited, 
                                 int componentId, map<int, int>& components) {
    visited.insert(node);
    components[node] = componentId;
    
    for(int neighbor : g.getNeighbors(node)) {
        if(visited.find(neighbor) == visited.end()) {
            DFS_Helper(g, neighbor, visited, componentId, components);
        }
    }
}

// DFS Connected Components
map<int, int> CoreAlgorithms::DFS_Components(const Graph& g) {
    map<int, int> components;
    set<int> visited;
    int componentId = 0;
    
    vector<int> nodes = g.getAllNodes();
    
    for(int start : nodes) {
        if(visited.find(start) != visited.end()) continue;
        
        DFS_Helper(g, start, visited, componentId, components);
        componentId++;
    }
    
    return components;
}

// DSU Constructor
DSU::DSU(const vector<int>& nodes) {
    for(int node : nodes) {
        parent[node] = node;
        rank[node] = 0;
    }
}

// Find with path compression
int DSU::find(int x) {
    if(parent[x] != x) {
        parent[x] = find(parent[x]); // Path compression
    }
    return parent[x];
}

// Union by rank
void DSU::unite(int x, int y) {
    int rootX = find(x);
    int rootY = find(y);
    
    if(rootX == rootY) return;
    
    if(rank[rootX] < rank[rootY]) {
        parent[rootX] = rootY;
    } else if(rank[rootX] > rank[rootY]) {
        parent[rootY] = rootX;
    } else {
        parent[rootY] = rootX;
        rank[rootX]++;
    }
}

bool DSU::connected(int x, int y) {
    return find(x) == find(y);
}

// DSU Connected Components
map<int, int> CoreAlgorithms::DSU_Components(const Graph& g) {
    vector<int> nodes = g.getAllNodes();
    DSU dsu(nodes);
    
    // Unite all connected nodes
    for(int node : nodes) {
        for(int neighbor : g.getNeighbors(node)) {
            dsu.unite(node, neighbor);
        }
    }
    
    // Assign component IDs
    map<int, int> rootToComponent;
    map<int, int> components;
    int componentId = 0;
    
    for(int node : nodes) {
        int root = dsu.find(node);
        if(rootToComponent.find(root) == rootToComponent.end()) {
            rootToComponent[root] = componentId++;
        }
        components[node] = rootToComponent[root];
    }
    
    return components;
}

// Count components
int CoreAlgorithms::countComponents(const map<int, int>& componentMap) {
    set<int> uniqueComponents;
    for(const auto& pair : componentMap) {
        uniqueComponents.insert(pair.second);
    }
    return uniqueComponents.size();
}

// Get nodes in each component
map<int, vector<int>> CoreAlgorithms::getComponentNodes(const map<int, int>& componentMap) {
    map<int, vector<int>> result;
    for(const auto& pair : componentMap) {
        result[pair.second].push_back(pair.first);
    }
    return result;
}

// BFS from single source (for later use)
map<int, int> CoreAlgorithms::BFS(const Graph& g, int source) {
    map<int, int> distances;
    queue<int> q;
    
    q.push(source);
    distances[source] = 0;
    
    while(!q.empty()) {
        int node = q.front();
        q.pop();
        
        for(int neighbor : g.getNeighbors(node)) {
            if(distances.find(neighbor) == distances.end()) {
                distances[neighbor] = distances[node] + 1;
                q.push(neighbor);
            }
        }
    }
    
    return distances;
}

// Compare performance of all three algorithms
void CoreAlgorithms::compareAlgorithms(const Graph& g) {
    cout << "\n=== COMPARING ALGORITHMS ===" << endl;
    
    // BFS
    auto start = chrono::high_resolution_clock::now();
    map<int, int> bfs_result = BFS_Components(g);
    auto end = chrono::high_resolution_clock::now();
    auto bfs_time = chrono::duration_cast<chrono::microseconds>(end - start).count();
    
    // DFS
    start = chrono::high_resolution_clock::now();
    map<int, int> dfs_result = DFS_Components(g);
    end = chrono::high_resolution_clock::now();
    auto dfs_time = chrono::duration_cast<chrono::microseconds>(end - start).count();
    
    // DSU
    start = chrono::high_resolution_clock::now();
    map<int, int> dsu_result = DSU_Components(g);
    end = chrono::high_resolution_clock::now();
    auto dsu_time = chrono::duration_cast<chrono::microseconds>(end - start).count();
    
    // Results
    cout << "\nAlgorithm    | Components | Time (μs)" << endl;
    cout << "-------------|------------|----------" << endl;
    cout << "BFS          | " << countComponents(bfs_result) << "          | " << bfs_time << endl;
    cout << "DFS          | " << countComponents(dfs_result) << "          | " << dfs_time << endl;
    cout << "DSU          | " << countComponents(dsu_result) << "          | " << dsu_time << endl;
}