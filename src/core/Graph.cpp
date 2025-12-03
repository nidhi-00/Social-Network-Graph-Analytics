#include "Graph.h"
#include <set>

Graph::Graph(int n, bool weighted, bool directed) 
    : numNodes(n), isWeighted(weighted), isDirected(directed) {
    for(int i = 0; i < n; i++) {
        adjList[i] = vector<int>();
    }
}

void Graph::addEdge(int u, int v, double weight) {
    if(adjList.find(u) == adjList.end()) {
        adjList[u] = vector<int>();
        numNodes = max(numNodes, u + 1);
    }
    if(adjList.find(v) == adjList.end()) {
        adjList[v] = vector<int>();
        numNodes = max(numNodes, v + 1);
    }
    
    adjList[u].push_back(v);
    if(!isDirected) {
        adjList[v].push_back(u);
    }
    
    edgeWeights[{min(u,v), max(u,v)}] = weight;
}

void Graph::removeEdge(int u, int v) {
    auto it = find(adjList[u].begin(), adjList[u].end(), v);
    if(it != adjList[u].end()) {
        adjList[u].erase(it);
    }
    
    if(!isDirected) {
        it = find(adjList[v].begin(), adjList[v].end(), u);
        if(it != adjList[v].end()) {
            adjList[v].erase(it);
        }
    }
    
    edgeWeights.erase({min(u,v), max(u,v)});
}

vector<int> Graph::getNeighbors(int node) const {
    if(adjList.find(node) != adjList.end()) {
        return adjList.at(node);
    }
    return vector<int>();
}

int Graph::getDegree(int node) const {
    return getNeighbors(node).size();
}

bool Graph::hasEdge(int u, int v) const {
    vector<int> neighbors = getNeighbors(u);
    return find(neighbors.begin(), neighbors.end(), v) != neighbors.end();
}

double Graph::getEdgeWeight(int u, int v) const {
    auto key = make_pair(min(u,v), max(u,v));
    if(edgeWeights.find(key) != edgeWeights.end()) {
        return edgeWeights.at(key);
    }
    return 1.0;
}

int Graph::getNumEdges() const {
    int count = 0;
    for(const auto& pair : adjList) {
        count += pair.second.size();
    }
    return isDirected ? count : count / 2;
}

void Graph::loadFromFile(string filename, bool weighted) {
    ifstream file(filename);
    if(!file.is_open()) {
        cerr << "Error: Could not open file " << filename << endl;
        return;
    }
    
    isWeighted = weighted;
    string line;
    int maxNode = -1;
    
    while(getline(file, line)) {
        if(line.empty() || line[0] == '#') continue;
        
        stringstream ss(line);
        int u, v;
        double w = 1.0;
        
        // Read u and v, optionally read weight
        if(ss >> u >> v) {
            ss >> w;  // Try to read weight (fails silently if not present)
            addEdge(u, v, w);
            maxNode = max(maxNode, max(u, v));
        }
    }
    
    file.close();
    numNodes = maxNode + 1;
    
    cout << "✓ Graph loaded from " << filename << endl;
    cout << "  Nodes: " << numNodes << ", Edges: " << getNumEdges() << endl;
}
void Graph::saveToFile(string filename) {
    ofstream file(filename);
    set<pair<int,int>> written;
    
    for(const auto& pair : adjList) {
        int u = pair.first;
        for(int v : pair.second) {
            if(!isDirected && written.find({min(u,v), max(u,v)}) != written.end()) {
                continue;
            }
            
            if(isWeighted) {
                file << u << " " << v << " " << getEdgeWeight(u, v) << "\n";
            } else {
                file << u << " " << v << "\n";
            }
            
            if(!isDirected) {
                written.insert({min(u,v), max(u,v)});
            }
        }
    }
    
    file.close();
    cout << "✓ Graph saved to " << filename << endl;
}

Graph Graph::generateErdosRenyi(int n, double p) {
    Graph g(n);
    srand(time(0));
    
    for(int i = 0; i < n; i++) {
        for(int j = i + 1; j < n; j++) {
            double random = (double)rand() / RAND_MAX;
            if(random < p) {
                g.addEdge(i, j);
            }
        }
    }
    
    cout << "✓ Generated Erdos-Renyi: " << n << " nodes, " 
         << g.getNumEdges() << " edges (p=" << p << ")" << endl;
    
    return g;
}

Graph Graph::generateBarabasiAlbert(int n, int m) {
    Graph g(m);
    
    for(int i = 0; i < m; i++) {
        for(int j = i + 1; j < m; j++) {
            g.addEdge(i, j);
        }
    }
    
    vector<int> degreeList;
    for(int i = 0; i < m; i++) {
        for(int j = 0; j < g.getDegree(i); j++) {
            degreeList.push_back(i);
        }
    }
    
    srand(time(0));
    
    for(int newNode = m; newNode < n; newNode++) {
        set<int> selected;
        
        while(selected.size() < m && degreeList.size() > 0) {
            int randIdx = rand() % degreeList.size();
            selected.insert(degreeList[randIdx]);
        }
        
        for(int node : selected) {
            g.addEdge(newNode, node);
            degreeList.push_back(newNode);
            degreeList.push_back(node);
        }
    }
    
    cout << "✓ Generated Barabasi-Albert: " << n << " nodes, " 
         << g.getNumEdges() << " edges (m=" << m << ")" << endl;
    
    return g;
}

void Graph::printGraph() const {
    cout << "\n=== GRAPH STRUCTURE ===" << endl;
    for(const auto& pair : adjList) {
        int node = pair.first;
        cout << "Node " << node << " (" << getDegree(node) << " friends): ";
        for(int neighbor : pair.second) {
            cout << neighbor;
            if(isWeighted) {
                cout << "(" << getEdgeWeight(node, neighbor) << ")";
            }
            cout << " ";
        }
        cout << endl;
    }
}

void Graph::printStats() const {
    cout << "\n=== GRAPH STATISTICS ===" << endl;
    cout << "Type: " << (isDirected ? "Directed" : "Undirected");
    if(isWeighted) cout << ", Weighted";
    cout << endl;
    
    cout << "Nodes: " << numNodes << endl;
    cout << "Edges: " << getNumEdges() << endl;
    
    double avgDegree = 0;
    int maxDegree = 0, minDegree = numNodes;
    
    for(const auto& pair : adjList) {
        int deg = pair.second.size();
        avgDegree += deg;
        maxDegree = max(maxDegree, deg);
        minDegree = min(minDegree, deg);
    }
    
    avgDegree /= numNodes;
    
    cout << "Average Degree: " << avgDegree << endl;
    cout << "Max Degree: " << maxDegree << endl;
    cout << "Min Degree: " << minDegree << endl;
    
    double density = (2.0 * getNumEdges()) / (numNodes * (numNodes - 1));
    cout << "Density: " << density << endl;
}

vector<int> Graph::getAllNodes() const {
    vector<int> nodes;
    for(const auto& pair : adjList) {
        nodes.push_back(pair.first);
    }
    return nodes;
}

void Graph::exportToDot(string filename) {
    ofstream file(filename);
    
    file << (isDirected ? "digraph" : "graph") << " G {" << endl;
    file << "  node [shape=circle, style=filled, fillcolor=lightblue];" << endl;
    file << "  overlap=false;" << endl;
    file << "  splines=true;" << endl;
    
    set<pair<int,int>> written;
    for(const auto& pair : adjList) {
        int u = pair.first;
        for(int v : pair.second) {
            if(!isDirected && written.find({min(u,v), max(u,v)}) != written.end()) {
                continue;
            }
            
            string edge = isDirected ? " -> " : " -- ";
            file << "  " << u << edge << v;
            
            if(isWeighted) {
                file << " [label=\"" << getEdgeWeight(u, v) << "\"]";
            }
            
            file << ";" << endl;
            
            if(!isDirected) {
                written.insert({min(u,v), max(u,v)});
            }
        }
    }
    
    file << "}" << endl;
    file.close();
    
    cout << "✓ Exported to " << filename << " (Graphviz format)" << endl;
    cout << "  Visualize with: dot -Tpng " << filename << " -o output.png" << endl;
}

void Graph::exportToGephi(string filename) {
    ofstream file(filename);
    
    file << "Source,Target";
    if(isWeighted) file << ",Weight";
    file << "\n";
    
    set<pair<int,int>> written;
    for(const auto& pair : adjList) {
        int u = pair.first;
        for(int v : pair.second) {
            if(!isDirected && written.find({min(u,v), max(u,v)}) != written.end()) {
                continue;
            }
            
            file << u << "," << v;
            if(isWeighted) {
                file << "," << getEdgeWeight(u, v);
            }
            file << "\n";
            
            if(!isDirected) {
                written.insert({min(u,v), max(u,v)});
            }
        }
    }
    
    file.close();
    cout << "✓ Exported to " << filename << " (Gephi CSV format)" << endl;
}
std::set<int> Graph::getNeighborsSet(int node) const {
    std::set<int> neighbors;
    auto it = adjList.find(node);
    if (it != adjList.end()) {
        for (int neighbor : it->second)
            neighbors.insert(neighbor);
    }
    return neighbors;
}

std::set<int> Graph::getAllNodesSet() const {
    std::set<int> nodes;
    for (const auto &pair : adjList)
        nodes.insert(pair.first);
    return nodes;
}


