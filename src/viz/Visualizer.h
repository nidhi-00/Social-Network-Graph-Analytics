#ifndef VISUALIZER_H
#define VISUALIZER_H

#include <string>
#include <vector>
#include <unordered_map>
#include <map>
#include "../core/Graph.h"

// =========================
// BASIC DOT EXPORT
// =========================
void exportToDot(const Graph &g,
                 const std::string &filename,
                 const std::vector<int>* labels = nullptr);

// =========================
// VISUALIZER CLASS
// =========================
class Visualizer {
public:

    // -------------------------
    // 1. Community Visualization
    // -------------------------
    static void exportCommunitiesToDot(
        const Graph &g,
        const std::unordered_map<int, int> &labels,
        const std::string &filename);

    static void exportCommunitiesCSV(
        const std::unordered_map<int, int> &labels,
        const std::string &filename);

    // -------------------------
    // 2. Overlapping Communities (CPM)
    // -------------------------
    static void exportOverlapCommunitiesDot(
        const Graph &g,
        const std::vector<std::vector<int>> &communities,
        const std::string &filename);

    static void exportOverlapCommunitiesCSV(
        const std::vector<std::vector<int>> &communities,
        const std::string &filename);

    // -------------------------
    // 3. Score-based Visualization (HITS, PR, Centrality)
    // -------------------------
    static void exportNodeScoresDot(
        const Graph &g,
        const std::map<int,double> &scores,
        const std::string &filename);

    static void exportNodeScoresCSV(
        const std::map<int,double> &scores,
        const std::string &filename);

    // -------------------------
    // 4. Ego-Net Visualization
    // -------------------------
    static void exportEgoNetDot(
        const Graph &g,
        int ego,
        const std::vector<int> &neighbors,
        const std::string &filename);

    // -------------------------
    // 5. Recommender Visualization
    // -------------------------
    static void exportRecommendationsDot(
        const Graph &g,
        int user,
        const std::vector<int> &recommended,
        const std::string &filename);

    static void exportRecommendationsCSV(
        int user,
        const std::vector<int> &recommended,
        const std::string &filename);
    static void exportWedgedDot(
        const Graph &g, 
        const std::unordered_map<int, std::set<int>> &nodeComms, 
        const std::string &filename);
};

#endif