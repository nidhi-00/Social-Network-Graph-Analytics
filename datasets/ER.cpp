#include "../src/core/Graph.h"
#include <bits/stdc++.h>
using namespace std;

int main() {
    int n = 17;         // number of nodes
    double p = 0.7;    // edge probability

    Graph g = Graph::generateErdosRenyi(n, p);
    
    ofstream out("edges.txt");
    set<pair<int,int>> seen;

    for (auto &it : g.getAllNodes()) {
        for (int nbr : g.getNeighbors(it)) {
            int u = min(it, nbr);
            int v = max(it, nbr);
            if (!seen.count({u,v})) {
                out << u << " " << v << "\n";
                seen.insert({u,v});
            }
        }
    }

    out.close();
    cout << "Saved to edges.txt\n";
    return 0;
}
