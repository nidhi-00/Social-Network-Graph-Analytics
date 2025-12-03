#include <iostream>
#include <chrono>
#include "src/core/Graph.h"
#include "src/algorithms/ChineseWhispersAblation.h"

#include <iomanip>
using namespace std;
using namespace std::chrono;

int main() {
    // Load graph
    Graph g;
    g.loadFromFile("datasets/karate.txt");
    
    ChineseWhispersAblation ablation(g);
    vector<CWAblationResult> results;
    
    cout << "\n=== TIMING DIAGNOSTIC ===" << endl;
    cout << "Graph: " << g.getNumNodes() << " nodes, " << g.getNumEdges() << " edges\n" << endl;
    
    // Test single run with different iterations
    vector<int> testIterations = {2, 5, 10, 20, 50, 100};
    
    for (int iters : testIterations) {
        auto start = high_resolution_clock::now();
        ablation.runConvergenceStudy(iters, 42, results);
        auto end = high_resolution_clock::now();
        
        double timeMs = duration<double, milli>(end - start).count();
        double timePerIter = timeMs / iters;
        
        cout << "Iterations: " << iters;
        cout << " | Total Time: " << fixed << setprecision(4) << timeMs << " ms";
        cout << " | Per Iteration: " << fixed << setprecision(4) << timePerIter << " ms" << endl;
    }
    
    cout << "\n✓ If times increase linearly, algorithm is working correctly" << endl;
    cout << "✗ If all times are ~0.1ms, algorithm is exiting early" << endl;
    
    return 0;
}