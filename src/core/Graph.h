#ifndef GRAPH_H
#define GRAPH_H

#include <vector>
#include <map>
#include <set>
#include <string>
#include <iostream>
#include <fstream>
#include <sstream>
#include <algorithm>
#include <random>
#include <ctime>

using namespace std;

class Graph {
private:
    int numNodes;
    map<int, vector<int>> adjList;
    map<pair<int,int>, double> edgeWeights;
    bool isWeighted;
    bool isDirected;
    
public:
    // Constructors
    Graph(int n = 0, bool weighted = false, bool directed = false);
    
    // Basic operations
    void addEdge(int u, int v, double weight = 1.0);
    void removeEdge(int u, int v);
    
    // Getters
    int getNumNodes() const { return numNodes; }
    int getNumEdges() const;
    vector<int> getNeighbors(int node) const;
    int getDegree(int node) const;
    bool hasEdge(int u, int v) const;
    double getEdgeWeight(int u, int v) const;
    map<int, vector<int>> getAdjList() const { return adjList; }
    
    // File I/O
    void loadFromFile(string filename, bool weighted = false);
    void saveToFile(string filename);
    
    // Graph generation
    static Graph generateErdosRenyi(int n, double p);
    static Graph generateBarabasiAlbert(int n, int m);
    
    // Utilities
    void printGraph() const;
    void printStats() const;
    vector<int> getAllNodes() const;
    
    // Export for visualization
    void exportToDot(string filename);
    void exportToGephi(string filename);

    //for percolation
    std::set<int> getNeighborsSet(int node) const;
    std::set<int> getAllNodesSet() const;
};

#endif
