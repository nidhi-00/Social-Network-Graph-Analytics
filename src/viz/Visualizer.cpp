#include "Visualizer.h"
#include <fstream>
#include <iomanip>
#include <sstream>
#include <set>
#include <cmath>

using namespace std;

// -------------------------
// COLOR PALETTES
// -------------------------
static const vector<string> COLORS = {
    "#1f77b4", "#ff7f0e", "#2ca02c", "#d62728",
    "#9467bd", "#8c564b", "#e377c2", "#7f7f7f",
    "#bcbd22", "#17becf"
};

string getColorForLabel(int label) {
    return COLORS[label % COLORS.size()];
}

string heatColor(double x) {
    // Normalize to 0–1
    double t = max(0.0, min(1.0, x));
    int r = 255;
    int g = (int)(255 * (1 - t));
    int b = (int)(80 * (1 - t));

    char buf[16];
    sprintf(buf, "#%02x%02x%02x", r, g, b);
    return string(buf);
}

// ==========================================================
// BASIC DOT EXPORT
// ==========================================================
void exportToDot(const Graph &g,
                 const string &filename,
                 const vector<int>* labels)
{
    ofstream fout(filename);
    if(!fout.is_open()) {
        cerr << "❌ Error: Unable to open " << filename << endl;
        return;
    }

    fout << "graph G {\n";
    fout << "  node [shape=circle, style=filled];\n";

    int n = g.getNumNodes();

    for(int i = 0; i < n; i++) {
        string color = "#cccccc";
        if(labels) color = getColorForLabel((*labels)[i]);
        fout << "  " << i << " [fillcolor=\"" << color << "\"];\n";
    }

    for(int u = 0; u < n; u++) {
        for(int v : g.getNeighbors(u)) {
            if(u < v)
                fout << "  " << u << " -- " << v << ";\n";
        }
    }

    fout << "}\n";
    fout.close();
    cout << "✓ DOT created: " << filename << endl;
}

// ==========================================================
// 1. Community Visualization
// ==========================================================
void Visualizer::exportCommunitiesToDot(
    const Graph &g,
    const unordered_map<int,int> &labels,
    const string &filename)
{
    ofstream fout(filename);
    if(!fout.is_open()) {
        cerr << "❌ Cannot write " << filename << endl;
        return;
    }

    fout << "graph G {\n";
    fout << "  node [shape=circle, style=filled, fontcolor=white];\n";

    for (auto &p : g.getAdjList()) {
        int u = p.first;
        int lab = (labels.count(u) ? labels.at(u) : -1);
        string color = (lab >= 0 ? getColorForLabel(lab) : "#000000");
        fout << "  " << u << " [fillcolor=\"" << color << "\"];\n";
    }

    for (auto &p : g.getAdjList()) {
        int u = p.first;
        for (int v : p.second) {
            if(u < v)
                fout << "  " << u << " -- " << v << ";\n";
        }
    }

    fout << "}\n";
    fout.close();
    cout << "✓ Community DOT created: " << filename << endl;
}

void Visualizer::exportCommunitiesCSV(
    const unordered_map<int,int> &labels,
    const string &filename)
{
    ofstream fout(filename);
    fout << "node,community\n";
    for(auto &p : labels)
        fout << p.first << "," << p.second << "\n";
    fout.close();
}

// ==========================================================
// 2. Overlapping Communities (CPM)
// ==========================================================
void Visualizer::exportOverlapCommunitiesDot(
    const Graph &g,
    const vector<vector<int>> &communities,
    const string &filename)
{
    ofstream fout(filename);
    fout << "graph G {\n";
    fout << "  node [shape=circle, style=filled];\n";

    // compute node → comma-separated list
    unordered_map<int, string> nodeLabel;

    for(int cid = 0; cid < (int)communities.size(); cid++) {
        for(int node : communities[cid]) {
            nodeLabel[node] += to_string(cid) + " ";
        }
    }

    for(auto &p : nodeLabel) {
        fout << "  " << p.first
             << " [label=\"" << p.first << "\\nC=" << p.second << "\"];\n";
    }

    for(auto &p : g.getAdjList()) {
        int u = p.first;
        for(int v : p.second)
            if(u < v)
                fout << "  " << u << " -- " << v << ";\n";
    }

    fout << "}\n";
    fout.close();
}

void Visualizer::exportOverlapCommunitiesCSV(
    const vector<vector<int>> &communities,
    const string &filename)
{
    ofstream fout(filename);
    fout << "community,node\n";
    for(int cid = 0; cid < (int)communities.size(); cid++)
        for(int node : communities[cid])
            fout << cid << "," << node << "\n";
    fout.close();
}

// ==========================================================
// 3. Score-based Visualization (HITS, PR, Centrality)
// ==========================================================
void Visualizer::exportNodeScoresDot(
    const Graph &g,
    const map<int,double> &scores,
    const string &filename)
{
    double maxv = 0;
    for(auto &p : scores) maxv = max(maxv, p.second);

    ofstream fout(filename);
    fout << "graph G {\n";
    fout << "  node [shape=circle, style=filled];\n";

    for(auto &adj : g.getAdjList()) {
        int u = adj.first;
        double s = (scores.count(u) ? scores.at(u) : 0.0);
        double t = (maxv > 0 ? s/maxv : 0.0);
        string color = heatColor(t);

        fout << "  " << u
             << " [label=\"" << u << "\\n" << fixed << setprecision(3) << s
             << "\", fillcolor=\"" << color << "\"];\n";
    }

    for(auto &p : g.getAdjList()) {
        int u = p.first;
        for(int v : p.second)
            if(u < v)
                fout << "  " << u << " -- " << v << ";\n";
    }

    fout << "}\n";
    fout.close();
}

void Visualizer::exportNodeScoresCSV(
    const map<int,double> &scores,
    const string &filename)
{
    ofstream fout(filename);
    fout << "node,score\n";
    for(auto &p : scores)
        fout << p.first << "," << p.second << "\n";
    fout.close();
}

// ==========================================================
// 4. Ego-Net Visualization
// ==========================================================
void Visualizer::exportEgoNetDot(
    const Graph &g,
    int ego,
    const vector<int> &neighbors,
    const string &filename)
{
    set<int> nb(neighbors.begin(), neighbors.end());

    ofstream fout(filename);
    fout << "graph G {\n";
    fout << "  node [shape=circle, style=filled];\n";

    fout << "  " << ego << " [fillcolor=\"red\"];\n";

    for(int v : neighbors)
        fout << "  " << v << " [fillcolor=\"blue\"];\n";

    for(int v : neighbors)
        fout << "  " << ego << " -- " << v << ";\n";

    fout << "}\n";
    fout.close();
}

// ==========================================================
// 5. Recommender Visualization
// ==========================================================
void Visualizer::exportRecommendationsDot(
    const Graph &g,
    int user,
    const vector<int> &recommended,
    const string &filename)
{
    ofstream fout(filename);
    fout << "graph G {\n";
    fout << "  node [shape=circle, style=filled];\n";

    fout << "  " << user << " [fillcolor=\"cyan\"];\n";

    for(int r : recommended)
        fout << "  " << r << " [fillcolor=\"green\"];\n";

    for(int r : recommended)
        fout << "  " << user << " -- " << r
             << " [style=dashed, color=\"green\"];\n";

    fout << "}\n";
    fout.close();
}

void Visualizer::exportRecommendationsCSV(
    int user,
    const vector<int> &recommended,
    const string &filename)
{
    ofstream fout(filename);
    fout << "user,recommended\n";
    for(int r : recommended)
        fout << user << "," << r << "\n";
    fout.close();
}
// HELPER
static unordered_map<int,int> toUnordered(const map<int,int> &mp) {
    unordered_map<int,int> out;
    for (auto &p : mp) out[p.first] = p.second;
    return out;
}

// ==========================================================
// 6. Wedged Overlapping Visualization (CPM)
// ==========================================================
void Visualizer::exportWedgedDot(
    const Graph &g, 
    const unordered_map<int, set<int>> &nodeComms, 
    const string &filename)
{
    ofstream fout(filename);
    if(!fout.is_open()) {
        cerr << "❌ Error: Unable to open " << filename << endl;
        return;
    }

    fout << "graph G {\n";
    fout << "  layout=sfdp;\n";
    fout << "  overlap=false;\n";
    fout << "  splines=true;\n";
    fout << "  node [shape=circle, style=filled];\n"; 

    // Extended Palette for overlaps
    vector<string> extColors = {
        "red", "blue", "green", "orange", "purple", "yellow", "cyan", "magenta", 
        "brown", "pink", "gold", "teal", "lavender", "salmon", "lightblue", "lime",
        "darkgreen", "indigo", "maroon", "turquoise"
    };

    // 1. Draw Nodes
    // We iterate over the adjacency list to ensure we get all nodes in the graph
    for (auto &p : g.getAdjList()) {
        int u = p.first;
        fout << "  " << u;

        // Check if node is in any community
        if (nodeComms.find(u) != nodeComms.end() && !nodeComms.at(u).empty()) {
            const auto& comms = nodeComms.at(u);

            // == OVERLAPPING (Wedged) ==
            if (comms.size() > 1) {
                fout << " [shape=circle, style=wedged, fillcolor=\"";
                int count = 0;
                for (int cID : comms) {
                    fout << extColors[cID % extColors.size()];
                    if (count < (int)comms.size() - 1) fout << ":";
                    count++;
                }
                fout << "\"]";
            } 
            // == SINGLE COMMUNITY ==
            else {
                int cID = *comms.begin();
                fout << " [fillcolor=\"" << extColors[cID % extColors.size()] << "\"]";
            }
        } else {
            // NO COMMUNITY
            fout << " [fillcolor=white, color=gray90]";
        }
        fout << ";\n";
    }

    // 2. Draw Edges
    for (auto &p : g.getAdjList()) {
        int u = p.first;
        for (int v : p.second) {
            if (u < v) 
                fout << "  " << u << " -- " << v << " [color=gray80];\n";
        }
    }

    fout << "}\n";
    fout.close();
    cout << "✓ Wedged DOT created: " << filename << endl;
}