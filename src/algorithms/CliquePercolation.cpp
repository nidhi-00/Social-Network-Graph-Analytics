#include "CliquePercolation.h"
#include <iostream>
#include <algorithm>
#include <stack>
#include <queue>
#include <fstream>

using namespace std;

/**
 * Recursively finds all k-cliques using a variant of the Bron–Kerbosch algorithm.
 */
void CliquePercolation::findCliquesRecursive(
    const Graph &g,
    set<int> potentialClique,
    set<int> remainingNodes,
    set<int> skipNodes,
    int k,
    vector<set<int>> &cliques)
{
    if (potentialClique.size() == k) {
        cliques.push_back(potentialClique);
        return;
    }

    while (!remainingNodes.empty()) {
        int v = *remainingNodes.begin();
        remainingNodes.erase(v);
        set<int> newClique = potentialClique;
        newClique.insert(v);

        set<int> neighbors = g.getNeighborsSet(v);
        set<int> newRemaining;
        set<int> newSkip;

        set_intersection(remainingNodes.begin(), remainingNodes.end(),
                         neighbors.begin(), neighbors.end(),
                         inserter(newRemaining, newRemaining.begin()));

        set_intersection(skipNodes.begin(), skipNodes.end(),
                         neighbors.begin(), neighbors.end(),
                         inserter(newSkip, newSkip.begin()));

        findCliquesRecursive(g, newClique, newRemaining, newSkip, k, cliques);
        skipNodes.insert(v);
    }
}

/**
 * Checks if two cliques share k−1 nodes.
 */
bool CliquePercolation::shareKMinusOne(const set<int> &a, const set<int> &b, int k)
{
    int count = 0;
    for (int node : a)
        if (b.find(node) != b.end())
            count++;
    return count >= k - 1;
}

/**
 * Main CPM driver.
 * 1. Finds all k-cliques.
 * 2. Builds a clique graph (connecting cliques sharing k−1 nodes).
 * 3. Finds connected components in clique graph → overlapping communities.
 */
// In CliquePercolation.cpp
unordered_map<int, set<int>> CliquePercolation::detectCommunities(const Graph &g, int k)
{
    vector<set<int>> cliques;
    set<int> allNodes = g.getAllNodesSet(); 

    // Step 1: Find all k-cliques
    findCliquesRecursive(g, {}, allNodes, {}, k, cliques);
    cout << "✓ Found " << cliques.size() << " cliques of size " << k << endl;

    // Step 2: Build clique graph
    vector<vector<int>> cliqueGraph(cliques.size());
    for (size_t i = 0; i < cliques.size(); i++) {
        for (size_t j = i + 1; j < cliques.size(); j++) {
            if (shareKMinusOne(cliques[i], cliques[j], k)) {
                cliqueGraph[i].push_back(j);
                cliqueGraph[j].push_back(i);
            }
        }
    }

    // Step 3: Find connected components in the clique graph
    vector<int> cliqueLabels(cliques.size(), -1);
    int currentLabel = 0;

    for (size_t i = 0; i < cliques.size(); i++) {
        if (cliqueLabels[i] != -1) continue;

        queue<int> q;
        q.push(i);
        cliqueLabels[i] = currentLabel;

        while (!q.empty()) {
            int c = q.front(); q.pop();
            for (int nb : cliqueGraph[c]) {
                if (cliqueLabels[nb] == -1) {
                    cliqueLabels[nb] = currentLabel;
                    q.push(nb);
                }
            }
        }
        currentLabel++;
    }

    // Step 4: Assign node-level community labels (Allowing Overlap)
    unordered_map<int, set<int>> nodeLabels;
    for (size_t i = 0; i < cliques.size(); i++) {
        int label = cliqueLabels[i];
        for (int node : cliques[i]) {
            nodeLabels[node].insert(label); // Insert adds to the set, doesn't overwrite
        }
    }

    cout << "✓ Found " << currentLabel << " overlapping communities" << endl;
    return nodeLabels;
}