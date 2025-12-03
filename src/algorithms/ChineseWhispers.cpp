#include "ChineseWhispers.h"
#include <unordered_map>
#include <random>
#include <algorithm>
#include <numeric>
#include <iostream>
#include <fstream>

std::vector<int> chineseWhispers(const Graph &g, int iterations, unsigned seed) {
    int n = g.getNumNodes();   // Make sure Graph has this function
    std::vector<int> labels(n);
    for (int i = 0; i < n; ++i) labels[i] = i; // initial label = node id

    std::mt19937 rng(seed);
    std::vector<int> order(n);
    std::iota(order.begin(), order.end(), 0);

    for (int it = 0; it < iterations; ++it) {
        std::shuffle(order.begin(), order.end(), rng);
        for (int v : order) {
            const auto &neighbors = g.getNeighbors(v);
            if (neighbors.empty()) continue;

            std::unordered_map<int, int> freq;
            for (int u : neighbors) {
                freq[labels[u]]++;
            }

            // Find label(s) with max frequency
            int maxFreq = 0;
            std::vector<int> bestLabels;
            for (auto &p : freq) {
                if (p.second > maxFreq) {
                    maxFreq = p.second;
                    bestLabels = {p.first};
                } else if (p.second == maxFreq) {
                    bestLabels.push_back(p.first);
                }
            }

            // Choose randomly among ties
            std::uniform_int_distribution<int> dist(0, (int)bestLabels.size() - 1);
            labels[v] = bestLabels[dist(rng)];
        }
    }

    return labels;
}

// OPTIONAL: helper to export CW results as CSV
void saveCWLabels(const std::vector<int>& labels, const std::string& path) {
    std::ofstream fout(path);
    fout << "node,label\n";
    for (size_t i = 0; i < labels.size(); ++i) {
        fout << i << "," << labels[i] << "\n";
    }
    fout.close();
}
