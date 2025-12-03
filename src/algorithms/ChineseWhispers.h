#ifndef CHINESE_WHISPERS_H
#define CHINESE_WHISPERS_H

#include <vector>
#include "../core/Graph.h"

// Runs the Chinese Whispers clustering algorithm.
// @param g: input graph
// @param iterations: number of label propagation iterations
// @param seed: random seed for reproducibility
// @return a vector of cluster labels, one per node
std::vector<int> chineseWhispers(const Graph &g, int iterations = 20, unsigned seed = 0);

#endif
