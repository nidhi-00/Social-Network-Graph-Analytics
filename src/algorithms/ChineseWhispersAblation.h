#ifndef CHINESE_WHISPERS_ABLATION_H
#define CHINESE_WHISPERS_ABLATION_H

#include <vector>
#include <string>
#include <sstream>
#include "../core/Graph.h"

class ChineseWhispersAblation {
public:
    ChineseWhispersAblation(const Graph& g);

    void runCompleteAblation(
        int trials,
        const std::string& csvOutput
    );

private:
    const Graph& g;

    // --- Individual ablations ---
    void seedAblation(int trials, std::stringstream& out);
    void nodeOrderAblation(int trials, std::stringstream& out);
    void iterationAblation(std::stringstream& out);
    void tieBreakingAblation(int trials, std::stringstream& out);
    void weightedVsUnweightedAblation(int trials, std::stringstream& out);
    void convergenceAblation(std::stringstream& out);

    // --- Helper metrics ---
    double computeModularity(const std::vector<int>& labels);
    int countCommunities(const std::vector<int>& labels);
    double computeEntropy(const std::vector<int>& labels);
    int largestCommunity(const std::vector<int>& labels);

    // --- Run CW with options ---
    std::vector<int> runCW(
        int iterations,
        unsigned seed,
        bool weighted,
        int tieStrategy,
        bool collectConvergence,
        std::vector<int>* convergenceOut
    );

    // --- Label save helper ---
    void saveLabels(const std::vector<int>& labels, const std::string& path);
};

#endif
