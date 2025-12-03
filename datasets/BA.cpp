#include "../src/core/Graph.h"
#include <bits/stdc++.h>
using namespace std;

int main() {
    // ---- Choose your BA parameters here ----
    int n = 50;   // total number of nodes
    int m = 10;    // edges per new node

    // Generate Barabási–Albert graph
    Graph g = Graph::generateBarabasiAlbert(n, m);

    // Change this path if you want a different output location/name
    ofstream out("ktruss_edges.txt");
    if (!out.is_open()) {
        cerr << "Error: could not open output file\n";
        return 1;
    }

    set<pair<int,int>> seen;

    // Write each undirected edge once as: u v
    for (int u : g.getAllNodes()) {
        for (int v : g.getNeighbors(u)) {
            int a = min(u, v);
            int b = max(u, v);
            if (!seen.count({a, b})) {
                out << a << " " << b << "\n";
                seen.insert({a, b});
            }
        }
    }

    out.close();
    cout << "Saved BA(" << n << "," << m << ") edges to datasets/ktruss_edges.txt\n";
    return 0;
}

