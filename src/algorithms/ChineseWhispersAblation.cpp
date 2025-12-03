#include "ChineseWhispersAblation.h"
#include "ChineseWhispers.h"
#include "../evaluation/Metrics.h"
#include <fstream>
#include <sstream>
#include <unordered_map>
#include <random>
#include <algorithm>
#include <iostream>
#include <cmath>
#include <filesystem>

ChineseWhispersAblation::ChineseWhispersAblation(const Graph& g) : g(g) {}


// =====================================================
//       Save label vector for ARI/NMI analysis
// =====================================================
void ChineseWhispersAblation::saveLabels(
    const std::vector<int>& labels,
    const std::string& path)
{
    std::ofstream fout(path);
    for (int x : labels)
        fout << x << "\n";
    fout.close();
}


// =====================================================
//                 MAIN CONTROLLER FUNCTION
// =====================================================
void ChineseWhispersAblation::runCompleteAblation(
    int trials,
    const std::string& csvOutput)
{
    std::filesystem::create_directories("results/labels");

    std::stringstream out;
    out << "SECTION,PARAM,VALUE,CLUSTERS,MODULARITY,LARGEST,ENTROPY\n";

    seedAblation(trials, out);
    nodeOrderAblation(trials, out);
    iterationAblation(out);
    tieBreakingAblation(trials, out);
    weightedVsUnweightedAblation(trials, out);
    convergenceAblation(out);

    std::ofstream fout(csvOutput);
    fout << out.str();
    fout.close();

    std::cout << "✓ CW Ablation saved to: " << csvOutput << "\n";
}


// =====================================================
//                SEED ABLATION
// =====================================================
void ChineseWhispersAblation::seedAblation(int trials, std::stringstream& out)
{
    for(int t = 0; t < trials; t++)
    {
        auto labels = runCW(20, t, false, 0, false, nullptr);

        saveLabels(labels, "results/labels/seed_" + std::to_string(t) + ".txt");

        out << "seed,"
            << "seed=" << t << ","
            << t << ","
            << countCommunities(labels) << ","
            << computeModularity(labels) << ","
            << largestCommunity(labels) << ","
            << computeEntropy(labels)
            << "\n";
    }
}


// =====================================================
//            NODE ORDER ABLATION  
// =====================================================
void ChineseWhispersAblation::nodeOrderAblation(int trials, std::stringstream& out)
{
    for(int t = 0; t < trials; t++)
    {
        auto labels = runCW(20, 123 + t, false, 0, false, nullptr);

        saveLabels(labels, "results/labels/order_" + std::to_string(t) + ".txt");

        out << "ordering,"
            << "shuffle=" << t << ","
            << t << ","
            << countCommunities(labels) << ","
            << computeModularity(labels) << ","
            << largestCommunity(labels) << ","
            << computeEntropy(labels)
            << "\n";
    }
}


// =====================================================
//         ITERATION COUNT ABLATION
// =====================================================
void ChineseWhispersAblation::iterationAblation(std::stringstream& out)
{
    std::vector<int> iters = {1, 2, 3, 5, 10, 20, 40, 80};

    for(int it : iters)
    {
        auto labels = runCW(it, 0, false, 0, false, nullptr);

        saveLabels(labels, "results/labels/iter_" + std::to_string(it) + ".txt");

        out << "iterations,"
            << it << ","
            << it << ","
            << countCommunities(labels) << ","
            << computeModularity(labels) << ","
            << largestCommunity(labels) << ","
            << computeEntropy(labels)
            << "\n";
    }
}


// =====================================================
//         TIE BREAKING STRATEGY ABLATION
// =====================================================
void ChineseWhispersAblation::tieBreakingAblation(int trials, std::stringstream& out)
{
    for(int strategy = 0; strategy < 3; strategy++)
    {
        auto labels = runCW(20, 99, false, strategy, false, nullptr);

        saveLabels(labels, "results/labels/tie_" + std::to_string(strategy) + ".txt");

        out << "tie_strategy,"
            << strategy << ","
            << strategy << ","
            << countCommunities(labels) << ","
            << computeModularity(labels) << ","
            << largestCommunity(labels) << ","
            << computeEntropy(labels)
            << "\n";
    }
}


// =====================================================
//        WEIGHTED vs UNWEIGHTED ABLATION
// =====================================================
void ChineseWhispersAblation::weightedVsUnweightedAblation(int trials, std::stringstream& out)
{
    for(int w = 0; w <= 1; w++)
    {
        auto labels = runCW(20, 42, (bool)w, 0, false, nullptr);

        saveLabels(labels, "results/labels/weight_" + std::to_string(w) + ".txt");

        out << "weights,"
            << (w ? "weighted" : "unweighted") << ","
            << w << ","
            << countCommunities(labels) << ","
            << computeModularity(labels) << ","
            << largestCommunity(labels) << ","
            << computeEntropy(labels)
            << "\n";
    }
}


// =====================================================
//                CONVERGENCE ABLATION
// =====================================================
void ChineseWhispersAblation::convergenceAblation(std::stringstream& out)
{
    std::vector<int> conv;

    runCW(200, 0, false, 0, true, &conv);

    int it = 0;
    for(int change : conv)
    {
        out << "convergence,"
            << "iter=" << it << ","
            << change << ","
            << "-,-,-,-\n";
        it++;
    }
}


// =====================================================
//                EXTENDED CW IMPLEMENTATION
// =====================================================
std::vector<int> ChineseWhispersAblation::runCW(
    int iterations,
    unsigned seed,
    bool weighted,
    int tieStrategy,
    bool collectConvergence,
    std::vector<int>* convOut
){
    int n = g.getNumNodes();
    std::vector<int> labels(n);
    for(int i = 0; i < n; i++) labels[i] = i;

    std::mt19937 rng(seed);
    std::vector<int> order(n);
    std::iota(order.begin(), order.end(), 0);

    if(collectConvergence) convOut->clear();

    for(int it = 0; it < iterations; it++)
    {
        std::shuffle(order.begin(), order.end(), rng);

        int changes = 0;

        for(int v : order)
        {
            const auto& neigh = g.getNeighbors(v);
            if(neigh.empty()) continue;

            std::unordered_map<int,double> freq;

            for(int u : neigh)
            {
                double w = weighted ? g.getEdgeWeight(v, u) : 1.0;
                freq[labels[u]] += w;
            }

            double best = -1;
            std::vector<int> bestLabels;

            for(auto& p : freq)
            {
                if(p.second > best)
                {
                    best = p.second;
                    bestLabels = {p.first};
                }
                else if(std::abs(p.second - best) < 1e-9)
                {
                    bestLabels.push_back(p.first);
                }
            }

            int chosen;
            if(tieStrategy == 0) {
                std::uniform_int_distribution<int> dist(0, bestLabels.size()-1);
                chosen = bestLabels[dist(rng)];
            } else if(tieStrategy == 1) {
                chosen = *std::min_element(bestLabels.begin(), bestLabels.end());
            } else {
                chosen = *std::max_element(bestLabels.begin(), bestLabels.end());
            }

            if(chosen != labels[v]) {
                labels[v] = chosen;
                changes++;
            }
        }

        if(collectConvergence)
            convOut->push_back(changes);

        if(changes == 0) break;
    }

    return labels;
}


// =====================================================
//                QUALITY METRICS
// =====================================================
double ChineseWhispersAblation::computeModularity(const std::vector<int>& labels)
{
    int n = g.getNumNodes();
    double m2 = 2.0 * g.getNumEdges();  // 2m

    double Q = 0.0;

    for(int u = 0; u < n; u++)
    {
        int cu = labels[u];
        int du = g.getDegree(u);

        const auto& neigh = g.getNeighbors(u);
        for(int v : neigh)
        {
            if(u >= v) continue;

            int cv = labels[v];
            int dv = g.getDegree(v);

            double A = 1.0;
            double expected = (du * dv) / m2;

            if(cu == cv)
                Q += (A - expected);
        }
    }

    return Q / m2;
}

int ChineseWhispersAblation::countCommunities(const std::vector<int>& L)
{
    std::unordered_map<int,int> mp;
    for(int x : L) mp[x]++;
    return mp.size();
}

int ChineseWhispersAblation::largestCommunity(const std::vector<int>& L)
{
    std::unordered_map<int,int> mp;
    for(int x : L) mp[x]++;
    int mx = 0;
    for(auto& p : mp) mx = std::max(mx, p.second);
    return mx;
}

double ChineseWhispersAblation::computeEntropy(const std::vector<int>& L)
{
    std::unordered_map<int,int> mp;
    for(int x : L) mp[x]++;

    double H = 0;
    double size = L.size();

    for(auto& p : mp)
    {
        double p_i = p.second / size;
        H -= p_i * std::log2(p_i);
    }

    return H;
}
