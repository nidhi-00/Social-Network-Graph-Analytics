#pragma once
#include <vector>
#include <string>
#include <utility>
#include "core/Graph.h"

namespace Recommender {

struct EvalResult {
    int usersEvaluated = 0;
    long long hits = 0;
    long long predicted = 0;
    long long relevant = 0;
    double precision = 0.0;
    double recall = 0.0;
};

std::vector<std::pair<int,double>> recommendCommonNeighbors(
    const Graph& g,
    int user,
    int topK = 10,
    int maxCandidates = 200000
);

// Personalized PageRank recommender
std::vector<std::pair<int,double>> recommendPPR(
    const Graph& g,
    int user,
    int topK = 10,
    double alpha = 0.15,    // restart prob
    int maxIters = 50,
    double tol = 1e-10
);

// Holdout evaluation (edge split): remove test edges, recommend, measure precision/recall.
EvalResult evaluateHoldout(
    const Graph& full,
    const std::string& algo,  // "cn" or "ppr"
    int topK = 10,
    double testFrac = 0.1,
    unsigned seed = 42,
    int maxUsers = 200,       // for speed on big graphs
    double pprAlpha = 0.15,
    int pprIters = 50
);

// Compare both recommenders on same split
void compareAndExport(
    const Graph& g,
    const std::string& baseName,
    int topK = 10,
    double testFrac = 0.1,
    unsigned seed = 42,
    int maxUsers = 200
);

// Ablation: sweep k for CN and sweep alpha for PPR
void ablateAndExport(
    const Graph& g,
    const std::string& baseName,
    double testFrac = 0.1,
    unsigned seed = 42,
    int maxUsers = 200
);

} // namespace Recommender
