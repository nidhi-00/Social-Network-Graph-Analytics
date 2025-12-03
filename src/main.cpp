#include "core/Graph.h"
#include "algorithms/CoreAlgorithms.h"
#include "algorithms/LabelPropagation.h"
#include "algorithms/HITS.h"
#include <iostream>
#include <string>
#include "bonus/Centrality.h"
#include "algorithms/KTruss.h"
#include "algorithms/EgoNet.h"
#include "algorithms/EgoNetAblation.h"
#include "algorithms/ChineseWhispers.h"
#include "viz/Visualizer.h"
#include "algorithms/CliquePercolation.h"
#include "evaluation/Metrics.h"
#include "algorithms/ChineseWhispersAblation.h"
#include "bonus/PageRank.h"
#include "bonus/Recommender.h"
using namespace std;

// --- [START INSERTION 1] ---
#include <chrono>   
#include <iomanip>  

// Struct to hold report metrics
struct CommunityStats {
    int overlapCount;
    double avgDensity;
};

// Helper: Calculates Density & Overlap for the report
CommunityStats analyzeCPM(const Graph &g, const unordered_map<int, set<int>> &nodeLabels) {
    CommunityStats stats = {0, 0.0};
    
    // 1. Calculate Overlap (Nodes in >1 community)
    for (auto const& [node, labels] : nodeLabels) {
        if (labels.size() > 1) stats.overlapCount++;
    }

    // 2. Invert Map to get Community -> Nodes
    unordered_map<int, vector<int>> communities;
    for (auto const& [node, labels] : nodeLabels) {
        for (int label : labels) communities[label].push_back(node);
    }

    // 3. Calculate Density
    double totalDensity = 0.0;
    int commCount = 0;

    for (auto const& [id, nodes] : communities) {
        if (nodes.size() < 2) continue; 
        
        int actualEdges = 0;
        long long maxEdges = (long long)nodes.size() * (nodes.size() - 1) / 2;

        // Count internal edges
        for (size_t i = 0; i < nodes.size(); i++) {
            // Using vector neighbors (safe for your Graph class)
            vector<int> nVec = g.getNeighbors(nodes[i]);
            set<int> neighbors(nVec.begin(), nVec.end()); 

            for (size_t j = i + 1; j < nodes.size(); j++) {
                if (neighbors.count(nodes[j])) actualEdges++;
            }
        }
        if (maxEdges > 0) totalDensity += (double)actualEdges / maxEdges;
        commCount++;
    }

    if (commCount > 0) stats.avgDensity = totalDensity / commCount;
    return stats;
}


// 1. Calculate Conductance for a single cluster (Cut / Volume)
double getClusterConductance(const Graph& g, const set<int>& community) {
    if (community.empty()) return 0.0;

    double cutSize = 0;
    double volume = 0;

    for (int node : community) {
        // Volume = Total degree of nodes in the cluster
        volume += g.getDegree(node);

        // Cut = Edges leaving the cluster
        vector<int> neighbors = g.getNeighbors(node);
        for (int neighbor : neighbors) {
            // If neighbor is NOT in the set, the edge connects to outside
            if (community.find(neighbor) == community.end()) {
                cutSize++;
            }
        }
    }

    if (volume == 0) return 0.0;
    return cutSize / volume;
}

// 2. Wrapper to calculate Average Conductance for CPM results
double calculateAverageConductance(const Graph& g, const unordered_map<int, set<int>>& nodeLabels) {
    // Invert the map: Node -> {Communities}  TO  CommunityID -> {Nodes}
    map<int, set<int>> communityMap;
    for (const auto& pair : nodeLabels) {
        int node = pair.first;
        for (int commID : pair.second) {
            communityMap[commID].insert(node);
        }
    }

    if (communityMap.empty()) return 0.0;

    double totalConductance = 0;
    int validClusters = 0;

    for (const auto& pair : communityMap) {
        const set<int>& members = pair.second;
        
        // Filter: Ignore tiny cliques (size < 3) to avoid noise
        if (members.size() < 3) continue; 

        totalConductance += getClusterConductance(g, members);
        validClusters++;
    }

    return (validClusters > 0) ? (totalConductance / validClusters) : 0.0;
}


// Helper: convert map<int,int> → unordered_map<int,int>
unordered_map<int,int> toUnordered(const map<int,int> &mp) {
    unordered_map<int,int> out;
    for (auto &p : mp) out[p.first] = p.second;
    return out;
}

// Helper: convert vector<double> -> map<int,double> (for Visualizer)
static std::map<int,double> toScoreMap(const std::vector<double> &v) {
    std::map<int,double> m;
    for (int i = 0; i < (int)v.size(); ++i) m[i] = v[i];
    return m;
}

// Helper: extract file base name (karate.txt → karate.txt)
string baseName(const string &path) {
    return path.substr(path.find_last_of("/\\") + 1);
}

void printHelp() {
    cout << "\n╔══════════════════════════════════════════════════╗" << endl;
    cout << "║   SOCIAL NETWORK ANALYSIS - Command Line Tool   ║" << endl;
    cout << "╚══════════════════════════════════════════════════╝" << endl;
    cout << "\nUSAGE: ./social_network [command] [arguments]" << endl;
    
    cout << "\n📊 GRAPH OPERATIONS:" << endl;
    cout << "  load <file>                    Load graph from file (undirected)" << endl;
    cout << "  load_directed <file>           Load graph from file (directed)" << endl;
    cout << "  save <file>                    Save graph to file" << endl;
    cout << "  print                          Display graph structure" << endl;
    cout << "  stats                          Show graph statistics" << endl;
    cout << "  export <file.dot>              Export for visualization" << endl;
    
    cout << "\n🎲 GRAPH GENERATION:" << endl;
    cout << "  random <n> <p>                 Generate Erdos-Renyi graph" << endl;
    cout << "  scalefree <n> <m>              Generate Barabasi-Albert graph" << endl;
    
    cout << "\n🔍 CORE ALGORITHMS:" << endl;
    cout << "  load_bfs <file>                Load and run BFS" << endl;
    cout << "  load_dfs <file>                Load and run DFS" << endl;
    cout << "  load_dsu <file>                Load and run DSU" << endl;
    cout << "  load_compare <file>            Load and compare all algorithms" << endl;
    
    cout << "\n📚 LITERATURE ALGORITHMS:" << endl;
    cout << "  labelprop <file>               Label Propagation (undirected)" << endl;
    cout << "  labelprop_directed <file>      Label Propagation (directed)" << endl;
    cout << "  hits <file>                    HITS Algorithm (undirected)" << endl;
    cout << "  hits_directed <file>           HITS Algorithm (directed)" << endl;

    cout << "\n🎯 CENTRALITY MEASURES:" << endl;
    cout << "  betweenness <file>             Betweenness Centrality (bridge nodes)" << endl;
    cout << "  closeness <file>               Closeness Centrality (central nodes)" << endl;
    cout << "  degree <file>                  Degree Centrality (connection count)" << endl;
    cout << "  centrality <file>              Compare all centrality measures" << endl;
    cout << "  centrality_csv <file> <csv>    Export all centralities to CSV" << endl;
    cout << "  centrality_corr <file>         Correlation matrix of centralities" << endl;
    
    cout << "\n  ABLATION STUDIES:" << endl;
    cout << "  egonet_ablation <file> [n]     EgoNet ablation study (test n seed nodes)" << endl;
    cout << "  cw_ablation <file> [trials]    Chinese Whispers ablation study" << endl;
    
    cout << "\n 💡 EXAMPLES:" << endl;
    cout << "  ./social_network load_bfs datasets/karate.txt" << endl;
    cout << "  ./social_network load_compare datasets/facebook.txt" << endl;
    cout << "  ./social_network hits_directed datasets/political_blogs.txt" << endl;
    cout << "  ./social_network random 100 0.1" << endl;

    cout << "\n BONUS:" << endl;
    cout << "  pagerank <file>                PageRank Algorithm" << endl;
    cout << "  recommender <file> <node_id>    Recommend friends for node_id" << endl;
    cout << endl;
}

int main(int argc, char* argv[]) {
    Graph g;
    
    if(argc < 2) {
        printHelp();
        return 0;
    }
    
    string command = argv[1];
    
    // LOAD (UNDIRECTED)
    if(command == "load") {
        if(argc < 3) {
            cout << "❌ Error: Provide filename" << endl;
            cout << "Usage: ./social_network load <filename>" << endl;
            return 1;
        }
        g.loadFromFile(argv[2]);
        g.printStats();
    }
    
    // LOAD DIRECTED
    else if(command == "load_directed") {
        if(argc < 3) {
            cout << "❌ Error: Provide filename" << endl;
            cout << "Usage: ./social_network load_directed <filename>" << endl;
            return 1;
        }
        g = Graph(0, false, true); // weighted=false, directed=true
        g.loadFromFile(argv[2]);
        g.printStats();
    }
    
    // SAVE
    else if(command == "save") {
        if(argc < 3) {
            cout << "❌ Error: Provide filename" << endl;
            return 1;
        }
        g.saveToFile(argv[2]);
    }
    
    // PRINT
    else if(command == "print") {
        g.printGraph();
    }
    
    // STATS
    else if(command == "stats") {
        g.printStats();
    }
    
    // EXPORT
    else if(command == "export") {
        if(argc < 3) {
            cout << "❌ Error: Provide output filename" << endl;
            return 1;
        }
        g.exportToDot(argv[2]);
    }
    
    // RANDOM
    else if(command == "random") {
        if(argc < 4) {
            cout << "❌ Error: Provide n and p" << endl;
            cout << "Usage: ./social_network random <n> <p>" << endl;
            return 1;
        }
        int n = stoi(argv[2]);
        double p = stod(argv[3]);
        g = Graph::generateErdosRenyi(n, p);
        g.printStats();
    }
    
    // SCALEFREE
    else if(command == "scalefree") {
        if(argc < 4) {
            cout << "❌ Error: Provide n and m" << endl;
            cout << "Usage: ./social_network scalefree <n> <m>" << endl;
            return 1;
        }
        int n = stoi(argv[2]);
        int m = stoi(argv[3]);
        g = Graph::generateBarabasiAlbert(n, m);
        g.printStats();
    }
    
    // LOAD AND BFS
    else if(command == "load_bfs") {
        if(argc < 3) {
            cout << "❌ Error: Provide filename" << endl;
            cout << "Usage: ./social_network load_bfs <filename>" << endl;
            return 1;
        }
        g.loadFromFile(argv[2]);
        g.printStats();
        
        auto components = CoreAlgorithms::BFS_Components(g);
        int numComponents = CoreAlgorithms::countComponents(components);
        // --- Visualization ---
auto comp_unordered = toUnordered(components);
string base = baseName(argv[2]);

Visualizer::exportCommunitiesToDot(
    g, comp_unordered,
    "results/visualizations/bfs_" + base + ".dot"
);

Visualizer::exportCommunitiesCSV(
    comp_unordered,
    "results/tables/bfs_" + base + ".csv"
);

cout << "✓ BFS visualization exported.\n";

        cout << "\n✓ BFS Found " << numComponents << " connected components" << endl;
        
        auto compNodes = CoreAlgorithms::getComponentNodes(components);
        for(const auto& pair : compNodes) {
            cout << "  Component " << pair.first << ": " 
                 << pair.second.size() << " nodes" << endl;
        }
    }
    
    // LOAD AND DFS
    else if(command == "load_dfs") {
        if(argc < 3) {
            cout << "❌ Error: Provide filename" << endl;
            cout << "Usage: ./social_network load_dfs <filename>" << endl;
            return 1;
        }
        g.loadFromFile(argv[2]);
        g.printStats();
        
        auto components = CoreAlgorithms::DFS_Components(g);
        auto comp_unordered = toUnordered(components);
string base = baseName(argv[2]);

Visualizer::exportCommunitiesToDot(
    g, comp_unordered,
    "results/visualizations/dfs_" + base + ".dot"
);
Visualizer::exportCommunitiesCSV(
    comp_unordered,
    "results/tables/dfs_" + base + ".csv"
);

cout << "✓ DFS visualization exported.\n";

        int numComponents = CoreAlgorithms::countComponents(components);
        cout << "\n✓ DFS Found " << numComponents << " connected components" << endl;
        
        auto compNodes = CoreAlgorithms::getComponentNodes(components);
        for(const auto& pair : compNodes) {
            cout << "  Component " << pair.first << ": " 
                 << pair.second.size() << " nodes" << endl;
        }
    }
    
    // LOAD AND DSU
    else if(command == "load_dsu") {
        if(argc < 3) {
            cout << "❌ Error: Provide filename" << endl;
            cout << "Usage: ./social_network load_dsu <filename>" << endl;
            return 1;
        }
        g.loadFromFile(argv[2]);
        g.printStats();
        
        auto components = CoreAlgorithms::DSU_Components(g);
        auto comp_unordered = toUnordered(components);
string base = baseName(argv[2]);

Visualizer::exportCommunitiesToDot(
    g, comp_unordered,
    "results/visualizations/dsu_" + base + ".dot"
);
Visualizer::exportCommunitiesCSV(
    comp_unordered,
    "results/tables/dsu_" + base + ".csv"
);

cout << "✓ DSU visualization exported.\n";

        int numComponents = CoreAlgorithms::countComponents(components);
        cout << "\n✓ DSU Found " << numComponents << " connected components" << endl;
        
        auto compNodes = CoreAlgorithms::getComponentNodes(components);
        for(const auto& pair : compNodes) {
            cout << "  Component " << pair.first << ": " 
                 << pair.second.size() << " nodes" << endl;
        }
    }
    
    // LOAD AND COMPARE ALL
    else if(command == "load_compare") {
        if(argc < 3) {
            cout << "❌ Error: Provide filename" << endl;
            cout << "Usage: ./social_network load_compare <filename>" << endl;
            return 1;
        }
        g.loadFromFile(argv[2]);
        g.printStats();
        CoreAlgorithms::compareAlgorithms(g);
    }
    
    // BFS (on empty graph - will show 0)
    else if(command == "bfs") {
        auto components = CoreAlgorithms::BFS_Components(g);
        int numComponents = CoreAlgorithms::countComponents(components);
        cout << "\n✓ BFS Found " << numComponents << " connected components" << endl;
        
        auto compNodes = CoreAlgorithms::getComponentNodes(components);
        for(const auto& pair : compNodes) {
            cout << "  Component " << pair.first << ": " 
                 << pair.second.size() << " nodes" << endl;
        }
    }
    
    // DFS (on empty graph - will show 0)
    else if(command == "dfs") {
        auto components = CoreAlgorithms::DFS_Components(g);
        int numComponents = CoreAlgorithms::countComponents(components);
        cout << "\n✓ DFS Found " << numComponents << " connected components" << endl;
        
        auto compNodes = CoreAlgorithms::getComponentNodes(components);
        for(const auto& pair : compNodes) {
            cout << "  Component " << pair.first << ": " 
                 << pair.second.size() << " nodes" << endl;
        }
    }
    
    // DSU (on empty graph - will show 0)
    else if(command == "dsu") {
        auto components = CoreAlgorithms::DSU_Components(g);
        int numComponents = CoreAlgorithms::countComponents(components);
        cout << "\n✓ DSU Found " << numComponents << " connected components" << endl;
        
        auto compNodes = CoreAlgorithms::getComponentNodes(components);
        for(const auto& pair : compNodes) {
            cout << "  Component " << pair.first << ": " 
                 << pair.second.size() << " nodes" << endl;
        }
    }
    
    // COMPARE (on empty graph)
    else if(command == "compare") {
        CoreAlgorithms::compareAlgorithms(g);
    }
    
    // LABEL PROPAGATION (UNDIRECTED)
    else if(command == "labelprop") {
        if(argc < 3) {
            cout << "❌ Error: Provide filename" << endl;
            return 1;
        }
        g.loadFromFile(argv[2]);
        g.printStats();
        
        cout << "\n=== LABEL PROPAGATION ===" << endl;
        auto labels = LabelPropagation::detectCommunities(g);
        unordered_map<int,int> lab = toUnordered(labels);
string base = baseName(argv[2]);

Visualizer::exportCommunitiesToDot(
    g, lab,
    "results/visualizations/labelprop_" + base + ".dot"
);
Visualizer::exportCommunitiesCSV(
    lab,
    "results/tables/labelprop_" + base + ".csv"
);

cout << "✓ Label Propagation visualization exported.\n";

        int numComm = LabelPropagation::countCommunities(labels);
        double mod = LabelPropagation::calculateModularity(g, labels);
        
        cout << "✓ Found " << numComm << " communities" << endl;
        cout << "  Modularity: " << mod << endl;
        
        auto communities = LabelPropagation::getCommunityNodes(labels);
        for(const auto& pair : communities) {
            cout << "  Community " << pair.first << ": " 
                 << pair.second.size() << " nodes" << endl;
        }
    }
    
    // LABEL PROPAGATION (DIRECTED)
    else if(command == "labelprop_directed") {
        if(argc < 3) {
            cout << "❌ Error: Provide filename" << endl;
            return 1;
        }
        g = Graph(0, false, true); // Create directed graph
        g.loadFromFile(argv[2]);
        g.printStats();
        
        cout << "\n=== LABEL PROPAGATION (DIRECTED) ===" << endl;
        auto labels = LabelPropagation::detectCommunities(g);
        int numComm = LabelPropagation::countCommunities(labels);
        double mod = LabelPropagation::calculateModularity(g, labels);
        
        cout << "✓ Found " << numComm << " communities" << endl;
        cout << "  Modularity: " << mod << endl;
        
        auto communities = LabelPropagation::getCommunityNodes(labels);
        for(const auto& pair : communities) {
            cout << "  Community " << pair.first << ": " 
                 << pair.second.size() << " nodes" << endl;
        }
    }
    // CHINESE WHISPERS CLUSTERING
    else if(command == "chinese_whispers") {
        if(argc < 3) {
            cout << "❌ Error: Provide filename" << endl;
            cout << "Usage: ./social_network chinese_whispers <filename> [iterations=20] [seed=0]" << endl;
            return 1;
        }

        string filename = argv[2];
        int iterations = (argc > 3) ? stoi(argv[3]) : 20;
        unsigned seed = (argc > 4) ? stoi(argv[4]) : 0;

        g.loadFromFile(filename);
        g.printStats();

        cout << "\n=== CHINESE WHISPERS CLUSTERING ===" << endl;
        auto labels = chineseWhispers(g, iterations, seed);

        // Save results
        string out_csv = "results/tables/chinese_whispers_" + filename.substr(filename.find_last_of("/\\") + 1) + ".csv";
        ofstream fout(out_csv);
        fout << "node,label\n";
        for(size_t i = 0; i < labels.size(); ++i)
            fout << i << "," << labels[i] << "\n";
        fout.close();

        cout << "✓ Clustering complete. Saved results to: " << out_csv << endl;

        // Visualization export (optional if Visualizer ready)
        string out_dot = "results/visualizations/chinese_whispers_" + filename.substr(filename.find_last_of("/\\") + 1) + ".dot";
        exportToDot(g, out_dot, &labels);
        cout << "✓ Visualization exported to: " << out_dot << endl;
        cout << "💡 Run: dot -Tpng " << out_dot << " -o output.png" << endl;
    }

    // CHINESE WHISPERS ABLATION STUDY
// CHINESE WHISPERS ABLATION STUDY
else if(command == "cw_ablation") {
    if(argc < 3) {
        cout << "❌ Error: Provide filename" << endl;
        cout << "Usage: ./social_network cw_ablation <file> [num_trials]" << endl;
        return 1;
    }
    
    g.loadFromFile(argv[2]);
    g.printStats();
    
    int numTrials = (argc > 3) ? stoi(argv[3]) : 5;
    
    // Create ablation object
    ChineseWhispersAblation ablation(g);
    
    // Export to CSV
    string base = baseName(argv[2]);
    string csvFile = "results/tables/cw_ablation_" + base + ".csv";
    
    // Run complete ablation
    ablation.runCompleteAblation(numTrials, csvFile);
}
// CLIQUE PERCOLATION METHOD (CPM)
    else if (command == "cpm") {
        if (argc < 4) {
            cout << "❌ Error: Usage: ./social_network cpm <file> <k>" << endl;
            return 1;
        }

        string filename = argv[2];
        int k = stoi(argv[3]);
        g.loadFromFile(filename);
        g.printStats();

        cout << "\n=== CLIQUE PERCOLATION METHOD (CPM) ===" << endl;
        
        // 1. Run Algorithm
        auto overlappingLabels = CliquePercolation::detectCommunities(g, k);

        string base = filename.substr(filename.find_last_of("/\\") + 1);
        string dotFile = "results/visualisations/cpm_" + base + ".dot";
        string csvFile = "results/tables/cpm_" + base + ".csv";

        // 2. Export Visuals (Calling the new Visualizer function)
        Visualizer::exportWedgedDot(g, overlappingLabels, dotFile);

        // 3. Export CSV
        ofstream csv(csvFile);
        csv << "node,community\n";
        int overlapCount = 0;
        for(auto const& [node, comms] : overlappingLabels) {
            if(comms.size() > 1) overlapCount++;
            for(int c : comms) {
                csv << node << "," << c << "\n";
            }
        }
        csv.close();

        cout << "✓ Found " << overlappingLabels.size() << " nodes in communities." << endl;
        cout << "✓ Nodes in multiple communities: " << overlapCount << endl;
        cout << "✓ CSV saved to: " << csvFile << endl;
        cout << "\n🖼️  RENDER COMMAND: dot -Tpng " << dotFile << " -o output.png" << endl;
    }

    // HITS ALGORITHM (UNDIRECTED)
    else if(command == "hits") {
        if(argc < 3) {
            cout << "❌ Error: Provide filename" << endl;
            return 1;
        }
        g.loadFromFile(argv[2]);
        g.printStats();
        
        cout << "\n=== HITS ALGORITHM ===" << endl;
        auto scores = HITS::calculateScores(g);
        
        cout << "\nTop 10 Hubs (best recommenders):" << endl;
        auto topHubs = HITS::getTopNodes(scores.hub, 10);
        for(size_t i = 0; i < topHubs.size(); i++) {
            cout << "  " << (i+1) << ". Node " << topHubs[i].first 
                 << " (score: " << topHubs[i].second << ")" << endl;
        }
        string base = baseName(argv[2]);

Visualizer::exportNodeScoresDot(
    g, scores.hub,
    "results/visualizations/hits_hub_" + base + ".dot"
);
Visualizer::exportNodeScoresCSV(
    scores.hub,
    "results/tables/hits_hub_" + base + ".csv"
);

Visualizer::exportNodeScoresDot(
    g, scores.authority,
    "results/visualizations/hits_auth_" + base + ".dot"
);
Visualizer::exportNodeScoresCSV(
    scores.authority,
    "results/tables/hits_auth_" + base + ".csv"
);

cout << "✓ HITS visualization exported.\n";

        
        cout << "\nTop 10 Authorities (most important):" << endl;
        auto topAuth = HITS::getTopNodes(scores.authority, 10);
        for(size_t i = 0; i < topAuth.size(); i++) {
            cout << "  " << (i+1) << ". Node " << topAuth[i].first 
                 << " (score: " << topAuth[i].second << ")" << endl;
        }
    }
    
    // HITS ALGORITHM (DIRECTED)
    else if(command == "hits_directed") {
        if(argc < 3) {
            cout << "❌ Error: Provide filename" << endl;
            return 1;
        }
        g = Graph(0, false, true); // Create directed graph
        g.loadFromFile(argv[2]);
        g.printStats();
        
        cout << "\n=== HITS ALGORITHM (DIRECTED) ===" << endl;
        auto scores = HITS::calculateScores(g);
        
        cout << "\nTop 10 Hubs (best recommenders):" << endl;
        auto topHubs = HITS::getTopNodes(scores.hub, 10);
        for(size_t i = 0; i < topHubs.size(); i++) {
            cout << "  " << (i+1) << ". Node " << topHubs[i].first 
                 << " (score: " << topHubs[i].second << ")" << endl;
        }
        
        cout << "\nTop 10 Authorities (most important):" << endl;
        auto topAuth = HITS::getTopNodes(scores.authority, 10);
        for(size_t i = 0; i < topAuth.size(); i++) {
            cout << "  " << (i+1) << ". Node " << topAuth[i].first 
                 << " (score: " << topAuth[i].second << ")" << endl;
        }
    }
    // K-TRUSS DECOMPOSITION
    else if(command == "ktruss") {
        if(argc < 4) {
            cout << "❌ Error: Provide filename and k value" << endl;
            cout << "Usage: ./social_network ktruss <file> <k>" << endl;
            cout << "Example: ./social_network ktruss datasets/karate.txt 3" << endl;
            return 1;
        }
        g.loadFromFile(argv[2]);
        g.printStats();
        
        int k = stoi(argv[3]);
        
        cout << "\n=== K-TRUSS DECOMPOSITION (k=" << k << ") ===" << endl;
        Graph truss = KTruss::decompose(g, k);
        
        KTruss::printTrussStats(truss, k);
        string base = baseName(argv[2]);
auto comp = KTruss::getTrussComponents(truss);  // if your API returns labels

unordered_map<int,int> lab = toUnordered(comp);

Visualizer::exportCommunitiesToDot(
    truss, lab,
    "results/visualizations/ktruss_" + base + ".dot"
);

Visualizer::exportCommunitiesCSV(
    lab,
    "results/tables/ktruss_" + base + ".csv"
);

cout << "✓ k-Truss visualization exported.\n";

    }
    
    // FIND ALL K-TRUSSES
    else if(command == "ktruss_all") {
        if(argc < 3) {
            cout << "❌ Error: Provide filename" << endl;
            return 1;
        }
        g.loadFromFile(argv[2]);
        g.printStats();
        
        cout << "\n=== FINDING ALL K-TRUSSES ===" << endl;
        auto trusses = KTruss::findAllTrusses(g, 10);
        
        cout << "\n=== SUMMARY ===" << endl;
        cout << "Found " << trusses.size() << " different k-trusses" << endl;
    }
    
    // EGO-NET EXPANSION (single node)
    else if(command == "egonet") {
        if(argc < 4) {
            cout << "❌ Error: Provide filename and ego node ID" << endl;
            cout << "Usage: ./social_network egonet <file> <node_id>" << endl;
            cout << "Example: ./social_network egonet datasets/karate.txt 0" << endl;
            return 1;
        }
        g.loadFromFile(argv[2]);
        g.printStats();
        
        int ego = stoi(argv[3]);
        
        cout << "\n=== EGO-NET EXPANSION (ego=" << ego << ") ===" << endl;
        set<int> egoNet = EgoNet::expand(g, ego);
        
        cout << "\n✓ Ego network contains " << egoNet.size() << " nodes:" << endl;
        cout << "  ";
        for(int node : egoNet) {
            cout << node << " ";
        }
        cout << endl;
        
        double mod = EgoNet::calculateModularity(g, egoNet);
        cout << "  Modularity: " << mod << endl;
        vector<int> egoNeighbors(egoNet.begin(), egoNet.end());

Visualizer::exportEgoNetDot(
    g, ego,
    egoNeighbors,
    "results/visualizations/egonet_" + baseName(argv[2]) + "_ego" + to_string(ego) + ".dot"
);

cout << "✓ EgoNet visualization exported.\n";

    }
    
    // EGO-NET EXPANSION (multiple nodes)
    else if(command == "egonet_all") {
        if(argc < 3) {
            cout << "❌ Error: Provide filename" << endl;
            return 1;
        }
        g.loadFromFile(argv[2]);
        g.printStats();
        
        cout << "\n=== EGO-NET EXPANSION (Top 10 nodes) ===" << endl;
        auto egoNets = EgoNet::expandAll(g, 10);
        
        cout << "\n=== SUMMARY ===" << endl;
        cout << "Generated " << egoNets.size() << " ego networks" << endl;
        
        // Show size distribution
        cout << "\nEgo network sizes:" << endl;
        for(const auto& pair : egoNets) {
            cout << "  Ego " << pair.first << ": " 
                 << pair.second.size() << " nodes" << endl;
        }
    }
        // BETWEENNESS CENTRALITY
else if(command == "betweenness") {
    if(argc < 3) {
        cout << "❌ Error: Provide filename" << endl;
        return 1;
    }
    g.loadFromFile(argv[2]);
    g.printStats();
    
    cout << "\n=== BETWEENNESS CENTRALITY ===" << endl;
    auto scores = Centrality::betweennessCentrality(g);
    auto top = Centrality::getTopNodes(scores, 10);
    
    cout << "Top 10 Bridge Nodes:" << endl;
    for(size_t i = 0; i < top.size(); i++) {
        cout << "  " << (i+1) << ". Node " << top[i].first 
             << " (score: " << top[i].second << ")" << endl;
    }
}

// CLOSENESS CENTRALITY
else if(command == "closeness") {
    if(argc < 3) {
        cout << "❌ Error: Provide filename" << endl;
        return 1;
    }
    g.loadFromFile(argv[2]);
    g.printStats();
    
    cout << "\n=== CLOSENESS CENTRALITY ===" << endl;
    auto scores = Centrality::closenessCentrality(g);
    auto top = Centrality::getTopNodes(scores, 10);
    
    cout << "Top 10 Central Nodes:" << endl;
    for(size_t i = 0; i < top.size(); i++) {
        cout << "  " << (i+1) << ". Node " << top[i].first 
             << " (score: " << top[i].second << ")" << endl;
    }
}

// DEGREE CENTRALITY
else if(command == "degree") {
    if(argc < 3) {
        cout << "❌ Error: Provide filename" << endl;
        return 1;
    }
    g.loadFromFile(argv[2]);
    g.printStats();
    
    cout << "\n=== DEGREE CENTRALITY ===" << endl;
    auto scores = Centrality::degreeCentrality(g);
    auto top = Centrality::getTopNodes(scores, 10);
    
    cout << "Top 10 Connected Nodes:" << endl;
    for(size_t i = 0; i < top.size(); i++) {
        cout << "  " << (i+1) << ". Node " << top[i].first 
             << " (degree: " << (int)top[i].second << ")" << endl;
    }
}

// COMPARE ALL CENTRALITY MEASURES
else if(command == "centrality") {
    if(argc < 3) {
        cout << "❌ Error: Provide filename" << endl;
        return 1;
    }
    g.loadFromFile(argv[2]);
    g.printStats();
    Centrality::compareAllMeasures(g);
}
// --- [START INSERTION 2] ---
// REPORT STUDY: CPM Parameter Sensitivity + Ablation
// CPM STUDY: Parameter Sensitivity + Ablation (With Visualization)
else if (command == "cpm_study") {
    if (argc < 3) {
            cout << "Usage: ./social_network cpm_study <file>" << endl;
            return 1;
    }
    g.loadFromFile(argv[2]);
    string base = baseName(argv[2]); // Extract filename for saving
    g.printStats();

    /*cout << "\n==========================================================" << endl;
    cout << " 1. PARAMETER SENSITIVITY (CPM k=3,4,5)" << endl;
    cout << "==========================================================" << endl;
    cout << "K | Overlaps (Bridges) | Avg Density | Runtime (ms)" << endl;
    cout << "--|--------------------|-------------|-------------" << endl;

    // Loop k=3 to 5
    for (int k = 3; k <= 5; k++) {
        auto start = chrono::high_resolution_clock::now();
        
        // A. Run CPM
        auto results = CliquePercolation::detectCommunities(g, k);
        
        auto end = chrono::high_resolution_clock::now();
        double time = chrono::duration_cast<chrono::milliseconds>(end - start).count();
        CommunityStats stats = analyzeCPM(g, results);

        // B. Export CPM Visualization (Wedged/Overlapping)
        string cpmFile = "results/visualisations/cpm_study_" + base + "_k" + to_string(k) + ".dot";
        Visualizer::exportWedgedDot(g, results, cpmFile);

        cout << k << " | " 
                << left << setw(18) << stats.overlapCount << " | " 
                << fixed << setprecision(3) << setw(11) << stats.avgDensity << " | " 
                << time << endl;
    }*/

    cout << "\n==========================================================" << endl;
    cout << " 2. ABLATION BASELINE: Label Propagation (LPA)" << endl;
    cout << "==========================================================" << endl;
    
    auto start = chrono::high_resolution_clock::now();
    
    // A. Run LPA (Baseline)
    auto lpaLabels = LabelPropagation::detectCommunities(g); 
    
    auto end = chrono::high_resolution_clock::now();
    double lpaTime = chrono::duration_cast<chrono::milliseconds>(end - start).count();

    // B. Export LPA Visualization (Solid Colors - Hard Partition)
    // Note: We use toUnordered helper to match Visualizer signature
    string lpaFile = "results/visualisations/cpm_study_LPA_baseline_" + base + ".dot";
    Visualizer::exportCommunitiesToDot(g, toUnordered(lpaLabels), lpaFile);

    cout << "LPA Runtime      : " << lpaTime << " ms" << endl;
    cout << "LPA Overlaps     : 0 (Hard Partitioning)" << endl;
    cout << "Visual Comparison:" << endl;
    cout << "  [CPM] " << "results/visualizations/cpm_study_" + base + "_k3.dot" << " (Shows Overlaps)" << endl;
    cout << "  [LPA] " << lpaFile << " (Shows Loss of Bridges)" << endl;
}

// EXPORT CENTRALITY MEASURES TO CSV

else if(command == "centrality_csv") {
    if(argc < 4) {
        cout << "❌ Error: Provide input and output files" << endl;
        cout << "Usage: ./social_network centrality_csv <input_file> <output_csv>" << endl;
        return 1;
    }
    g.loadFromFile(argv[2]);
    g.printStats();
    
    cout << "\nCalculating all centrality measures..." << endl;
    Centrality::exportAllCentralityCSV(g, argv[3]);
}

// CORRELATION MATRIX
else if(command == "centrality_corr") {
    if(argc < 3) {
        cout << "❌ Error: Provide filename" << endl;
        cout << "Usage: ./social_network centrality_corr <filename>" << endl;
        return 1;
    }
    g.loadFromFile(argv[2]);
    g.printStats();
    
    Centrality::computeCorrelationMatrix(g);
}

    // EGONET ABLATION STUDY
    else if(command == "egonet_ablation") {
        if(argc < 3) {
            cout << "❌ Error: Provide filename" << endl;
            cout << "Usage: ./social_network egonet_ablation <file> [num_seeds]" << endl;
            return 1;
        }
        
        g.loadFromFile(argv[2]);
        g.printStats();
        
        int numSeeds = (argc > 3) ? stoi(argv[3]) : 10;
        
        cout << "\n=== RUNNING EGONET ABLATION STUDY ===" << endl;
        cout << "Testing with " << numSeeds << " seed nodes..." << endl;
        
        auto results = EgoNetAblation::runAblationStudy(g, numSeeds);
        
        // Print comparison
        EgoNetAblation::printComparison(results);
        
        // Export to CSV
        string base = baseName(argv[2]);
        string csvFile = "results/tables/egonet_ablation_" + base + ".csv";
        EgoNetAblation::exportResultsCSV(results, csvFile);
        
        cout << "\n📊 Ablation study complete!" << endl;
        cout << "💡 Use the CSV to create visualizations in Excel/Python" << endl;
    }

    // K-TRUSS EXPORT TO DOT FOR VISUALIZATION
    else if(command == "ktruss_export") {
        if(argc < 5) {
            cout << "❌ Error: Provide input file, output file, and k value" << endl;
            cout << "Usage: ./social_network ktruss_export <input.txt> <output.dot> <k>" << endl;
            cout << "Example: ./social_network ktruss_export datasets/karate.txt results/karate_3truss.dot 3" << endl;
            return 1;
        }
        
        string inputFile = argv[2];
        string outputFile = argv[3];
        int k = stoi(argv[4]);
        
        g.loadFromFile(inputFile);
        g.printStats();
        
        cout << "\n=== FINDING " << k << "-TRUSS ===" << endl;
        Graph truss = KTruss::decompose(g, k);
        
        int trussNodes = 0;
        for(int i = 0; i < truss.getNumNodes(); i++) {
            if(truss.getDegree(i) > 0) trussNodes++;
        }
        
        cout << "\n✓ " << k << "-truss extracted: " << trussNodes << " nodes, " 
             << truss.getNumEdges() << " edges" << endl;
        
        truss.exportToDot(outputFile);
        cout << "✓ Exported to " << outputFile << endl;
        cout << "\nTo generate image: dot -Tpng " << outputFile 
             << " -o " << outputFile.substr(0, outputFile.length()-4) << ".png" << endl;
    }
    
    // K-TRUSS COMPONENT ANALYSIS
    else if(command == "ktruss_components") {
        if(argc < 4) {
            cout << "❌ Error: Provide filename and k value" << endl;
            cout << "Usage: ./social_network ktruss_components <file> <k>" << endl;
            return 1;
        }
        
        g.loadFromFile(argv[2]);
        g.printStats();
        
        int k = stoi(argv[3]);
        
        cout << "\n=== K-TRUSS COMPONENT ANALYSIS (k=" << k << ") ===" << endl;
        Graph truss = KTruss::decompose(g, k);
        
        // Get connected components of the truss
        map<int,int> components = KTruss::getTrussComponents(truss);
        
        // Count components
        set<int> uniqueComps;
        for(const auto& p : components) {
            uniqueComps.insert(p.second);
        }
        
        cout << "\n✓ Found " << uniqueComps.size() << " connected components in " 
             << k << "-truss" << endl;
        
        // Show component sizes
        map<int, int> compSizes;
        for(const auto& p : components) {
            compSizes[p.second]++;
        }
        
        cout << "\nComponent sizes:" << endl;
        int compId = 0;
        for(const auto& p : compSizes) {
            cout << "  Component " << compId++ << ": " << p.second << " nodes" << endl;
        }
    }

    // =======================
    // BONUS: PAGERANK (undirected)
    // =======================
    else if(command == "pagerank") {
        if(argc < 4) {
            cout << "Usage: ./social_network pagerank <file> <power|mc> [iters=50] [damping=0.85] [topK=20] [steps=50] [walksPerNode=50] [seed=42]\n";
            return 1;
        }
        string file = argv[2];
        string algo = argv[3];

        int iters       = (argc > 4) ? stoi(argv[4]) : 50;
        double damping  = (argc > 5) ? stod(argv[5]) : 0.85;
        int topK        = (argc > 6) ? stoi(argv[6]) : 20;
        int steps       = (argc > 7) ? stoi(argv[7]) : 50;
        int walksPerNode= (argc > 8) ? stoi(argv[8]) : 50;
        unsigned seed   = (argc > 9) ? (unsigned)stoul(argv[9]) : 42;

        g.loadFromFile(file);
        g.printStats();

        string base = baseName(file);

        PageRank::PRResult r;
        if(algo == "power") {
            cout << "\n=== PageRank (Power Iteration) ===\n";
            r = PageRank::powerIteration(g, damping, iters);
        } else if(algo == "mc") {
            cout << "\n=== PageRank (Monte Carlo Random Surfer) ===\n";
            r = PageRank::monteCarloRandomSurfer(g, damping, steps, walksPerNode, seed);
        } else {
            cout << "❌ Unknown pagerank algo: " << algo << " (use power|mc)\n";
            return 1;
        }

        auto top = PageRank::topK(r.score, topK);
        cout << "\nTop " << topK << " nodes:\n";
        for(size_t i = 0; i < top.size(); ++i) {
            cout << "  " << (i+1) << ". Node " << top[i].first << " score=" << top[i].second << "\n";
        }

        auto scoreMap = toScoreMap(r.score);
        Visualizer::exportNodeScoresDot(g, scoreMap,
            "results/visualizations/pagerank_" + algo + "_" + base + ".dot");
        Visualizer::exportNodeScoresCSV(scoreMap,
            "results/tables/pagerank_" + algo + "_" + base + ".csv");

        cout << "✓ Exported DOT: results/visualizations/pagerank_" << algo << "_" << base << ".dot\n";
        cout << "✓ Exported CSV: results/tables/pagerank_" << algo << "_" << base << ".csv\n";
    }

    // =======================
    // BONUS: PAGERANK (directed)
    // =======================
    else if(command == "pagerank_directed") {
        if(argc < 4) {
            cout << "Usage: ./social_network pagerank_directed <file> <power|mc> [iters=50] [damping=0.85] [topK=20] [steps=50] [walksPerNode=50] [seed=42]\n";
            return 1;
        }
        string file = argv[2];
        string algo = argv[3];

        int iters       = (argc > 4) ? stoi(argv[4]) : 50;
        double damping  = (argc > 5) ? stod(argv[5]) : 0.85;
        int topK        = (argc > 6) ? stoi(argv[6]) : 20;
        int steps       = (argc > 7) ? stoi(argv[7]) : 50;
        int walksPerNode= (argc > 8) ? stoi(argv[8]) : 50;
        unsigned seed   = (argc > 9) ? (unsigned)stoul(argv[9]) : 42;

        g = Graph(0, false, true); // directed
        g.loadFromFile(file);
        g.printStats();

        string base = baseName(file);

        PageRank::PRResult r;
        if(algo == "power") {
            cout << "\n=== PageRank (Power Iteration, directed) ===\n";
            r = PageRank::powerIteration(g, damping, iters);
        } else if(algo == "mc") {
            cout << "\n=== PageRank (Monte Carlo Random Surfer, directed) ===\n";
            r = PageRank::monteCarloRandomSurfer(g, damping, steps, walksPerNode, seed);
        } else {
            cout << "❌ Unknown pagerank algo: " << algo << " (use power|mc)\n";
            return 1;
        }

        auto top = PageRank::topK(r.score, topK);
        cout << "\nTop " << topK << " nodes:\n";
        for(size_t i = 0; i < top.size(); ++i) {
            cout << "  " << (i+1) << ". Node " << top[i].first << " score=" << top[i].second << "\n";
        }

        auto scoreMap = toScoreMap(r.score);
        Visualizer::exportNodeScoresDot(g, scoreMap,
            "results/visualizations/pagerank_directed_" + algo + "_" + base + ".dot");
        Visualizer::exportNodeScoresCSV(scoreMap,
            "results/tables/pagerank_directed_" + algo + "_" + base + ".csv");

        cout << "✓ Exported DOT: results/visualizations/pagerank_directed_" << algo << "_" << base << ".dot\n";
        cout << "✓ Exported CSV: results/tables/pagerank_directed_" << algo << "_" << base << ".csv\n";
    }

    // =======================
    // BONUS: PAGERANK COMPARE (power vs mc, CSV only)
    // =======================
    else if(command == "pagerank_compare") {
        if(argc < 3) {
            cout << "Usage: ./social_network pagerank_compare <file> [damping=0.85] [iters=50] [steps=50] [walksPerNode=50] [seed=42]\n";
            return 1;
        }
        string file = argv[2];

        double damping   = (argc > 3) ? stod(argv[3]) : 0.85;
        int iters        = (argc > 4) ? stoi(argv[4]) : 50;
        int steps        = (argc > 5) ? stoi(argv[5]) : 50;
        int walksPerNode = (argc > 6) ? stoi(argv[6]) : 50;
        unsigned seed    = (argc > 7) ? (unsigned)stoul(argv[7]) : 42;

        g.loadFromFile(file);
        g.printStats();

        string base = baseName(file);
        PageRank::compareAndExport(g, base, damping, iters, steps, walksPerNode, seed);

        cout << "✓ Exported: results/tables/pagerank_compare_" << base << ".csv\n";
        cout << "  (Also exports per-algo CSVs + top20 CSVs)\n";
    }

    // =======================
    // BONUS: PAGERANK ABLATION (damping sweep, CSV only)
    // =======================
    else if(command == "pagerank_ablation") {
        if(argc < 3) {
            cout << "Usage: ./social_network pagerank_ablation <file> [iters=50] [steps=50] [walksPerNode=50] [seed=42]\n";
            return 1;
        }
        string file = argv[2];

        int iters        = (argc > 3) ? stoi(argv[3]) : 50;
        int steps        = (argc > 4) ? stoi(argv[4]) : 50;
        int walksPerNode = (argc > 5) ? stoi(argv[5]) : 50;
        unsigned seed    = (argc > 6) ? (unsigned)stoul(argv[6]) : 42;

        g.loadFromFile(file);
        g.printStats();

        string base = baseName(file);
        vector<double> dampings = {0.50, 0.70, 0.85, 0.90, 0.95}; // ablation sweep

        PageRank::ablateDampingAndExport(g, base, dampings, iters, steps, walksPerNode, seed);
        cout << "✓ Exported: results/tables/pagerank_ablation_" << base << ".csv\n";
    }

    // =======================
    // BONUS: RECOMMEND (single user)
    // =======================
    else if(command == "recommend") {
        if(argc < 5) {
            cout << "Usage: ./social_network recommend <file> <cn|ppr> <user> [topK=10] [alpha=0.15] [iters=50]\n";
            return 1;
        }
        string file = argv[2];
        string algo = argv[3];
        int user    = stoi(argv[4]);

        int topK     = (argc > 5) ? stoi(argv[5]) : 10;
        double alpha = (argc > 6) ? stod(argv[6]) : 0.15;
        int iters    = (argc > 7) ? stoi(argv[7]) : 50;

        g.loadFromFile(file);
        g.printStats();

        vector<pair<int,double>> recs;
        if(algo == "cn") {
            cout << "\n=== Recommender: Common Neighbors ===\n";
            recs = Recommender::recommendCommonNeighbors(g, user, topK, 200000);
        } else if(algo == "ppr") {
            cout << "\n=== Recommender: Personalized PageRank ===\n";
            recs = Recommender::recommendPPR(g, user, topK, alpha, iters);
        } else {
            cout << "❌ Unknown recommender algo: " << algo << " (use cn|ppr)\n";
            return 1;
        }

        for(size_t i = 0; i < recs.size(); ++i) {
            cout << "  " << (i+1) << ". Recommend " << recs[i].first
                << " score=" << recs[i].second << "\n";
        }

        cout << "✓ (CSV exported by Recommender for single-user recommendation)\n";
    }

    // =======================
    // BONUS: RECOMMEND_EVAL (holdout evaluation)
    // =======================
    else if(command == "recommend_eval") {
        if(argc < 4) {
            cout << "Usage: ./social_network recommend_eval <file> <cn|ppr> [topK=10] [testFrac=0.1] [seed=42] [maxUsers=200] [alpha=0.15] [iters=50]\n";
            return 1;
        }
        string file = argv[2];
        string algo = argv[3];

        int topK        = (argc > 4) ? stoi(argv[4]) : 10;
        double testFrac = (argc > 5) ? stod(argv[5]) : 0.1;
        unsigned seed   = (argc > 6) ? (unsigned)stoul(argv[6]) : 42;
        int maxUsers    = (argc > 7) ? stoi(argv[7]) : 200;
        double alpha    = (argc > 8) ? stod(argv[8]) : 0.15;
        int iters       = (argc > 9) ? stoi(argv[9]) : 50;

        g.loadFromFile(file);
        g.printStats();

        auto res = Recommender::evaluateHoldout(g, algo, topK, testFrac, seed, maxUsers, alpha, iters);

        cout << "\n=== Recommender Evaluation (" << algo << ") ===\n";
        cout << "Users evaluated: " << res.usersEvaluated << "\n";
        cout << "Hits=" << res.hits << " Predicted=" << res.predicted << " Relevant=" << res.relevant << "\n";
        cout << "Precision=" << res.precision << " Recall=" << res.recall << "\n";
    }

    // =======================
    // BONUS: RECOMMEND_COMPARE (CN vs PPR, CSV)
    // =======================
    else if(command == "recommend_compare") {
        if(argc < 3) {
            cout << "Usage: ./social_network recommend_compare <file> [topK=10] [testFrac=0.1] [seed=42] [maxUsers=200]\n";
            return 1;
        }
        string file = argv[2];

        int topK        = (argc > 3) ? stoi(argv[3]) : 10;
        double testFrac = (argc > 4) ? stod(argv[4]) : 0.1;
        unsigned seed   = (argc > 5) ? (unsigned)stoul(argv[5]) : 42;
        int maxUsers    = (argc > 6) ? stoi(argv[6]) : 200;

        g.loadFromFile(file);
        g.printStats();

        string base = baseName(file);
        Recommender::compareAndExport(g, base, topK, testFrac, seed, maxUsers);

        cout << "✓ Exported: results/tables/recommender_compare_" << base << ".csv\n";
    }

    // =======================
    // BONUS: RECOMMEND_ABLATION (K sweep for CN, alpha sweep for PPR, CSV)
    // =======================
    else if(command == "recommend_ablation") {
        if(argc < 3) {
            cout << "Usage: ./social_network recommend_ablation <file> [testFrac=0.1] [seed=42] [maxUsers=200]\n";
            return 1;
        }
        string file = argv[2];

        double testFrac = (argc > 3) ? stod(argv[3]) : 0.1;
        unsigned seed   = (argc > 4) ? (unsigned)stoul(argv[4]) : 42;
        int maxUsers    = (argc > 5) ? stoi(argv[5]) : 200;

        g.loadFromFile(file);
        g.printStats();

        string base = baseName(file);
        Recommender::ablateAndExport(g, base, testFrac, seed, maxUsers);

        cout << "✓ Exported: results/tables/recommender_ablation_" << base << ".csv\n";
    }

    
    // HELP
    else if(command == "help") {
        printHelp();
    }

    // --- [START BLOCK 2: PASTE INSIDE MAIN] ---
    // NEW COMMAND: CPM CONDUCTANCE ONLY
    else if (command == "cpm_conductance") {
        if (argc < 3) {
            cout << "❌ Error: Usage: ./social_network cpm_conductance <file>" << endl;
            return 1;
        }

        string filename = argv[2];
        g.loadFromFile(filename);
        g.printStats();

        cout << "\n=== CPM CONDUCTANCE ANALYSIS (k=3,4,5) ===" << endl;
        cout << "--------------------------------------------------------" << endl;
        cout << " k | Communities | Conductance (Lower=Better) | Runtime " << endl;
        cout << "---|-------------|----------------------------|---------" << endl;

        for (int k = 3; k <= 5; k++) {
            // 1. Run Algorithm
            auto start = chrono::high_resolution_clock::now();
            auto overlappingLabels = CliquePercolation::detectCommunities(g, k);
            auto end = chrono::high_resolution_clock::now();
            double time = chrono::duration_cast<chrono::milliseconds>(end - start).count();

            // 2. Calculate Metric
            double avgCond = calculateAverageConductance(g, overlappingLabels);
            
            // 3. Count meaningful communities (size >= 3)
            int meaningfulCommCount = 0;
            map<int, int> counts;
            for(auto const& [node, comms] : overlappingLabels) {
                for(int c : comms) counts[c]++;
            }
            for(auto const& [c, count] : counts) {
                if(count >= 3) meaningfulCommCount++;
            }

            // 4. Print Row
            cout << " " << k << " | " 
                 << left << setw(11) << meaningfulCommCount << " | " 
                 << fixed << setprecision(3) << setw(26) << avgCond << " | " 
                 << (int)time << " ms" << endl;
        }
        cout << "--------------------------------------------------------" << endl;
    }
    // --- [END BLOCK 2] ---

    // HITS ABLATION & METRICS STUDY
    else if (command == "hits_ablation") {
        if (argc < 3) { cout << "Usage: ./social_network hits_ablation <file>" << endl; return 1; }
        
        // 1. SETUP: Force Directed Graph (Essential for HITS to work properly)
        // Graph(weighted=false, directed=true)
        g = Graph(0, false, true); 
        g.loadFromFile(argv[2]);
        
        string filename = argv[2];
        cout << "\n=======================================================" << endl;
        cout << "  HITS ABLATION & PERFORMANCE STUDY" << endl;
        cout << "  Dataset: " << filename.substr(filename.find_last_of("/\\") + 1) << endl;
        cout << "=======================================================" << endl;

        // 2. RUN HITS (The Advanced Component)
        // METRIC: Runtime
        auto start = chrono::high_resolution_clock::now();
        
        HITS::Scores hitsScores = HITS::calculateScores(g, 100, 1e-6); // 100 max iter, tolerance
        
        auto end = chrono::high_resolution_clock::now();
        double runtime = chrono::duration_cast<chrono::milliseconds>(end - start).count();

        // 3. RUN BASELINE (Degree Centrality)
        // METRIC: Baseline comparison
        vector<pair<int, double>> degreeRank;
        for (int node : g.getAllNodes()) {
            degreeRank.push_back({node, (double)g.getDegree(node)});
        }
        sort(degreeRank.begin(), degreeRank.end(), 
             [](const pair<int, double>& a, const pair<int, double>& b) {
                 return a.second > b.second;
             });
        
        // 4. CALCULATE OVERLAP (The Ablation Metric)
        // We compare the Top-20 "Hubs" vs Top-20 "High Degree Nodes"
        int k = 20;
        auto topHubs = HITS::getTopNodes(hitsScores.hub, k);
        
        set<int> degreeTopSet;
        for(int i = 0; i < min((int)degreeRank.size(), k); i++) degreeTopSet.insert(degreeRank[i].first);

        int overlap = 0;
        cout << "\n[Comparison] HITS Hubs vs. Degree Centrality (Top " << k << ")" << endl;
        cout << "Rank | HITS Hub ID | Degree ID | Match?" << endl;
        cout << "-----|-------------|-----------|-------" << endl;
        
        for(int i = 0; i < min((int)topHubs.size(), k); i++) {
            int hubNode = topHubs[i].first;
            int degNode = (i < degreeRank.size()) ? degreeRank[i].first : -1;
            
            bool match = (degreeTopSet.count(hubNode));
            if(match) overlap++;
            
            cout << setw(4) << (i+1) << " | " 
                 << setw(11) << hubNode << " | " 
                 << setw(9) << degNode << " | " 
                 << (match ? "Yes" : "NO ") << endl;
        }

        double similarity = (double)overlap / k * 100.0;

        // 5. FINAL REPORT BLOCK (Matches Proposal Metrics)
        cout << "\n-------------------------------------------------------" << endl;
        cout << "METRICS REPORT FOR PROPOSAL:" << endl;
        cout << "-------------------------------------------------------" << endl;
        cout << "1. Runtime (Complexity):     " << runtime << " ms" << endl;
        cout << "2. Convergence Speed:        " << "(See iteration log above)" << endl;
        cout << "3. Ablation Loss Metric:     " << (100.0 - similarity) << "% Difference" << endl;
        cout << "   (Top-20 Similarity: " << similarity << "%)" << endl;
        cout << "-------------------------------------------------------" << endl;
        
        if (similarity > 80.0) {
            cout << "INTERPRETATION: High similarity. The graph topology makes Hubs and Authorities" << endl;
            cout << "synonymous with popularity (likely random/undirected structure)." << endl;
        } else {
            cout << "INTERPRETATION: Low similarity. HITS successfully identified unique" << endl;
            cout << "structural hubs that simple popularity metrics missed." << endl;
        }
        cout << "=======================================================" << endl;
    }

    // WEIGHTED HITS ANALYSIS (Section 9 Requirement)
    else if (command == "hits_weighted") {
        if (argc < 3) { cout << "Usage: ./social_network hits_weighted <weighted_file>" << endl; return 1; }
        
        cout << "\n=== WEIGHTED HITS ANALYSIS (Section 9) ===" << endl;
        cout << "Dataset: " << argv[2] << endl;
        cout << "Comparing influence rankings: Structure Only vs. Structure + Interaction Frequency." << endl;

        // 1. Run UNWEIGHTED Version (Baseline)
        // weighted=false, directed=false (Les Mis is undirected)
        Graph gUnweighted(0, false, false); 
        gUnweighted.loadFromFile(argv[2]); // Load ignores weights
        
        // Call HITS with useWeights = false
        auto scoresUn = HITS::calculateScores(gUnweighted, 100, 1e-6, false);
        auto topUn = HITS::getTopNodes(scoresUn.hub, 20);

        // 2. Run WEIGHTED Version (Experiment)
        // weighted=true, directed=false
        Graph gWeighted(0, true, false); 
        gWeighted.loadFromFile(argv[2]); // Load reads weights
        
        // Call HITS with useWeights = true
        auto scoresWt = HITS::calculateScores(gWeighted, 100, 1e-6, true);
        auto topWt = HITS::getTopNodes(scoresWt.hub, 20);

        // 3. Compare Rankings
        int overlap = 0;
        set<int> unweightedSet;
        for(auto p : topUn) unweightedSet.insert(p.first);

        cout << "\n[Comparison] Unweighted vs. Weighted Hubs (Top 20)" << endl;
        cout << "Rank | Unweighted ID | Weighted ID | Change?" << endl;
        cout << "-----|---------------|-------------|--------" << endl;

        for(int i=0; i<20; i++) {
            int uID = topUn[i].first;
            int wID = topWt[i].first;
            bool same = (unweightedSet.count(wID));
            if(same) overlap++;

            cout << setw(4) << (i+1) << " | " 
                 << setw(13) << uID << " | " 
                 << setw(11) << wID << " | " 
                 << (same ? "Same" : "NEW  <-- Shift") << endl;
        }

        double similarity = (double)overlap / 20.0 * 100.0;
        
        cout << "---------------------------------------" << endl;
        cout << "Ranking Similarity: " << similarity << "%" << endl;
        cout << "Observation: Introducing interaction frequency (weights) changed " 
             << (100.0 - similarity) << "% of the top influencers." << endl;
    }
    
    // UNKNOWN
    else {
        cout << "❌ Unknown command: " << command << endl;
        printHelp();
        return 1;
    }
    
    return 0;
}