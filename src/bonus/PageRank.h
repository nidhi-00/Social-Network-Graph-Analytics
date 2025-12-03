#pragma once
#include <vector>
#include <string>
#include <utility>
#include "core/Graph.h"

namespace PageRank {

struct PRResult {
    std::vector<double> score; // size = numNodes
    int iterations = 0;
    double l1_delta = 0.0;     // last iteration L1 change (or estimate noise)
    double runtime_ms = 0.0;
};

std::vector<std::pair<int,double>> topK(const std::vector<double>& score, int k);

// Algo 1: Power iteration PageRank (works for directed or undirected graphs)
PRResult powerIteration(
    const Graph& g,
    double damping = 0.85,
    int maxIters = 50,
    double tol = 1e-10,
    bool useWeights = false
);

// Algo 2: Monte-Carlo random surfer estimator
PRResult monteCarloRandomSurfer(
    const Graph& g,
    double damping = 0.85,
    int stepsPerWalk = 50,
    int walksPerNode = 50,
    unsigned seed = 42,
    bool useWeights = false
);

// Convenience: compare the two algorithms and export CSV
void compareAndExport(
    const Graph& g,
    const std::string& baseName,
    double damping = 0.85,
    int maxIters = 50,
    int stepsPerWalk = 50,
    int walksPerNode = 50,
    unsigned seed = 42
);

// Ablation: sweep damping and export CSV for both algos
void ablateDampingAndExport(
    const Graph& g,
    const std::string& baseName,
    const std::vector<double>& dampings,
    int maxIters = 50,
    int stepsPerWalk = 50,
    int walksPerNode = 50,
    unsigned seed = 42
);

} // namespace PageRank
