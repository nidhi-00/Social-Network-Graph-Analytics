#  Social Network Analysis

Graph-based analysis of social networks with community detection, centrality measures, and recommendation systems.

##  Features

- **Core Algorithms**: BFS, DFS, Union-Find (DSU) for connected components
- **Literature Algorithms**: Label Propagation, k-Truss, HITS, Ego-Net Expansion ,Chinese Whispers (CW) and Clique Percolation Method (CPM)
- **Centrality Measures**: Betweenness Centrality, Closeness Centrality with performance analysis
- **Graph Operations**: Load, save, generate random graphs, visualization export,Auto-generated DOT files with color-coded communities
- **Performance Analysis**: Algorithm comparison and benchmarking
- **Overlapping Communities**: CPM now supports detection of overlapping clusters
- **Datasets**: Support for real and synthetic graphs (directed/undirected)

## Quick Start

### Compilation
```bash
make
```

### Help Command
```bash
./social_network help
```

## 📖 Implemented Algorithms

### 1. Core Algorithms (Connected Components)

#### BFS (Breadth-First Search)
Finds connected components using queue-based level-order traversal.
```bash
./social_network load_bfs datasets/karate.txt
```

#### DFS (Depth-First Search)
Finds connected components using recursive stack-based traversal.
```bash
./social_network load_dfs datasets/karate.txt
```

#### DSU (Disjoint Set Union / Union-Find)
Finds connected components using union-find with path compression and rank optimization.
```bash
./social_network load_dsu datasets/facebook.txt
```

#### Compare All Core Algorithms
Benchmark and compare BFS, DFS, and DSU performance on the same graph.
```bash
./social_network load_compare datasets/lesmis_numeric.txt
```

---

### 2. Community Detection

#### Label Propagation
Semi-supervised community detection where nodes adopt the most frequent label among neighbors. Works iteratively until convergence.

**For Undirected Graphs:**
```bash
./social_network labelprop datasets/karate.txt
```

**For Directed Graphs:**
```bash
./social_network labelprop_directed datasets/political_blogs.txt
```

**Output:** Number of communities, modularity score, and community sizes.

---
#### Chinese Whispers

A randomized label propagation–based algorithm for fast community detection in undirected graphs.

```bash
./social_network chinese datasets/karate.txt
```
**Output:** Total number of communities, Community sizes
#### Clique Percolation Method (CPM)

Detects overlapping communities by finding k-cliques and merging those whose overlap is at least (k-1) nodes.
Works for undirected graphs and allows each node to belong to multiple communities.

```bash
./social_network cpm datasets/karate.txt 3

```
**Output:** Total number of communities, sizes of each community, and nodes belonging to multiple overlapping communities.

### 3. Link Analysis

#### HITS (Hyperlink-Induced Topic Search)
Identifies "hub" nodes (good sources) and "authority" nodes (high-quality content) using iterative score updates. Originally designed for web page ranking.

**For Undirected Graphs:**
```bash
./social_network hits datasets/karate.txt
```

**For Directed Graphs:**
```bash
./social_network hits_directed datasets/political_blogs.txt
```

**Output:** Top 10 hub nodes and top 10 authority nodes with scores.

---

### 4. Dense Subgraph Mining

#### k-Truss Decomposition
Finds k-truss subgraphs where each edge is part of at least (k-2) triangles. Useful for finding cohesive communities.

**Single k-value:**
```bash
./social_network ktruss datasets/karate.txt 3
```

**Find all k-trusses (k=3 to k=10):**
```bash
./social_network ktruss_all datasets/lesmis_numeric.txt
```

**Output:** Subgraph statistics including nodes, edges, and density.

---

### 5. Ego-Network Expansion

#### Ego-Net Expansion
Expands a network from a seed node (ego) by iteratively adding neighbors that improve modularity. Useful for local community detection.

**Single ego node:**
```bash
./social_network egonet datasets/karate.txt 0
```

**Top 10 high-degree nodes:**
```bash
./social_network egonet_all datasets/facebook.txt
```

**Output:** Ego network size, member nodes, and modularity score.

---

### 6. Centrality Measures

#### Betweenness Centrality
Identifies "bridge" nodes that lie on many shortest paths between other nodes. These nodes are crucial for information flow and network connectivity.

```bash
# Run betweenness centrality analysis
./social_network betweenness datasets/karate.txt
./social_network betweenness datasets/dolphins_numeric.txt
./social_network betweenness datasets/lesmis_numeric.txt
./social_network betweenness datasets/political_blogs.txt
./social_network betweenness datasets/facebook.txt
```

**Output:** Top 10 nodes with highest betweenness centrality scores.

#### Closeness Centrality
Identifies nodes that are closest to all other nodes in the network. These nodes can efficiently reach others and are often influential.

```bash
# Run closeness centrality analysis
./social_network closeness datasets/karate.txt
./social_network closeness datasets/dolphins_numeric.txt
./social_network closeness datasets/lesmis_numeric.txt
./social_network closeness datasets/political_blogs.txt
```

**Output:** Top 10 nodes with highest closeness centrality scores.

#### Compare All Centrality Measures
Runs both betweenness and closeness centrality with performance timing and comparison.

```bash
# Compare all centrality measures
./social_network centrality datasets/karate.txt
./social_network centrality datasets/dolphins_numeric.txt
./social_network centrality datasets/lesmis_numeric.txt
./social_network centrality datasets/political_blogs.txt
```

**Output:** Comparative analysis with timing information for both measures.

#### Export Centrality Results to CSV
Export centrality scores to CSV files for detailed analysis and visualization.

```bash
# Export centrality results to CSV
./social_network centrality_csv datasets/karate.txt results/karate_centrality.csv
./social_network centrality_csv datasets/dolphins_numeric.txt results/dolphins_centrality.csv
./social_network centrality_csv datasets/lesmis_numeric.txt results/lesmis_centrality.csv
./social_network centrality_csv datasets/political_blogs.txt results/political_blogs_centrality.csv
./social_network centrality_csv datasets/facebook.txt results/facebook_centrality.csv
```

**Output:** CSV file with columns: Node, Betweenness, Closeness

---

## 🔧 Graph Operations

### Load Graph
```bash
# Undirected graph
./social_network load datasets/karate.txt

# Directed graph
./social_network load_directed datasets/political_blogs.txt
```

### Generate Random Graphs

#### Erdős-Rényi (Random Graph)
```bash
./social_network random 100 0.1
# Parameters: n=100 nodes, p=0.1 edge probability
```

#### Barabási-Albert (Scale-Free Network)
```bash
./social_network scalefree 100 3
# Parameters: n=100 nodes, m=3 edges per new node
```

### Graph Statistics
```bash
./social_network stats
```
Shows: node count, edge count, average/min/max degree

### Export for Visualization
```bash
./social_network export output.dot
dot -Tpng output.dot -o graph.png
```

### Save Graph
```bash
./social_network save output.txt
```

---

## 🧪 Testing

### Run All Tests
```bash
./run_tests.sh
```

### Individual Dataset Tests
```bash
# Small graph (34 nodes)
./social_network load_compare datasets/karate.txt

# Medium graph (~250 edges)
./social_network labelprop datasets/lesmis_numeric.txt

# Large graph (~88k edges)
./social_network load_bfs datasets/facebook.txt

# Directed graph
./social_network hits_directed datasets/political_blogs.txt
```

##  Datasets

Included datasets in the `datasets/` directory:

### Small Graphs (Testing & Learning)
- **karate.txt** - Zachary's Karate Club
  - 34 nodes, 78 edges
  - Classic social network dataset
  - Good for: Algorithm testing, visualization

- **tiny.txt** - Minimal test graph
  - Small custom graph for debugging

### Medium Graphs
- **lesmis.txt** / **lesmis_numeric.txt** - Les Misérables Character Co-occurrences
  - 77 nodes, ~250 edges
  - Characters appearing together in chapters
  - Good for: Community detection, weighted graphs

- **dolphins_numeric.txt** - Dolphin Social Network
  - 62 nodes, 159 edges
  - Social connections between dolphins
  - Good for: Biological network analysis

### Large Graphs
- **facebook.txt** - Facebook Social Circles
  - ~4,000 nodes, ~88,000 edges
  - Anonymized friend connections
  - Good for: Scalability testing, ego-networks

### Directed Graphs
- **political_blogs.txt** - Political Blog Network
  - 1,490 nodes, 19,090 directed edges
  - Links between political blogs (with attributes)
  - Good for: HITS algorithm, directed community detection

### Dataset Format
```
# Edge list format (space-separated)
node1 node2 [weight]

# Example:
0 1
0 2
1 3 2.5
```

---

## 🏗️ Implementation Details

### Core Algorithms
- **BFS**: Queue-based traversal with O(V+E) time complexity
- **DFS**: Recursive stack-based traversal with O(V+E) time complexity  
- **DSU**: Union-Find with path compression and union by rank, O(α(n)) per operation

### Label Propagation
- Iterative semi-supervised learning algorithm
- Each node adopts most frequent label among neighbors
- Includes random tie-breaking for convergence
- Modularity calculation for quality assessment

### Chinese Whispers Implementation
- Iterative randomized label propagation
- Converges when no node changes label
- Time complexity: O(E × T), where T = iterations
- Only for *undirected graphs*

### Clique Percolation Implementation
- Enumerates all k-cliques
- Builds clique-adjacency graph
- Communities = connected components of the clique graph
- Supports *overlapping* community membership
- More expensive for high k


### HITS Algorithm
- Power iteration method for computing hub and authority scores
- Converges using L2 normalization
- Default: 100 max iterations, 1e-6 tolerance
- Works on both directed and undirected graphs

### k-Truss Decomposition
- Iteratively removes edges with insufficient triangle support
- k-truss: each edge participates in ≥(k-2) triangles
- Progressive removal until convergence
- Density calculation for cohesive subgraphs

### Ego-Net Expansion
- Modularity-based growth from the seed node
- Breadth-first exploration with quality filtering
- Only adds nodes that improve community modularity
- Automatic selection of high-degree seed nodes

### Centrality Measures
- **Betweenness Centrality**: Brandes algorithm for efficient all-pairs shortest paths
- **Closeness Centrality**: BFS-based distance calculation from each node
- Supports both directed and undirected graphs
- Normalized scores for fair comparison across networks

---

##  Project Structure
```
      AAD_pj/
├── Makefile
├── README.md
├── run_tests.sh
├── social_network
├── aad_random/
│   ├── dataset.ipynb
│   ├── dolphins_node_map.txt
│   ├── dolphins_numeric.txt
│   ├── facebook_combined.txt.gz
│   ├── facebook_edges.txt
│   ├── karate.txt
│   ├── lesmis_edges.txt
│   ├── lesmis_numeric.txt
│   ├── lesmis.gml
│   ├── lesmis.txt
│   ├── plot_karate_club.py
│   ├── polblogs_edges.txt
│   ├── polblogs.mtx
│   └── soc-dolphins.mtx
├── build/
│   ├── ChineseWhispers.o
│   ├── CliquePercolation.o
│   ├── CoreAlgorithms.o
│   ├── EgoNet.o
│   ├── Graph.o
│   ├── HITS.o
│   ├── KTruss.o
│   ├── LabelPropagation.o
│   ├── main.o
│   ├── Metrics.o
│   └── Visualizer.o
├── datasets/
│   ├── dolphins_numeric.txt
│   ├── facebook.txt
│   ├── karate.txt
│   ├── lesmis_numeric.txt
│   ├── lesmis.txt
│   ├── political_blogs.txt
│   └── tiny.txt
├── docs/
│   ├── ALGORITHMS.md
│   ├── API.md
│   └── USAGE.md
├── results/
│   ├── tables/
│   │   ├── chinese_whispers_karate.txt.csv
│   │   ├── chinese_whispers_lesmis.txt.csv
│   │   ├── cpm_karate.txt.csv
│   │   └── cpm_lesmis.txt.csv
│   └── visualizations/
│       ├── chinese_whispers_karate.txt.dot
│       ├── chinese_whispers_lesmis.txt.dot
│       ├── chw_karate.png
│       ├── cpm_karate.png
│       ├── cpm_karate.txt.dot
│       └── cpm_lesmis.txt.dot
├── src/
│   ├── main.cpp
│   ├── algorithms/
│   │   ├── ChineseWhispers.cpp
│   │   ├── ChineseWhispers.h
│   │   ├── CliquePercolation.cpp
│   │   ├── CliquePercolation.h
│   │   ├── CoreAlgorithms.cpp
│   │   ├── CoreAlgorithms.h
│   │   ├── EgoNet.cpp
│   │   ├── EgoNet.h
│   │   ├── HITS.cpp
│   │   ├── HITS.h
│   │   ├── KTruss.cpp
│   │   ├── KTruss.h
│   │   ├── LabelPropagation.cpp
│   │   └── LabelPropagation.h
│   ├── bonus/
│   │   ├── Centrality.cpp
│   │   ├── Centrality.h
│   │   ├── PageRank.cpp
│   │   ├── PageRank.h
│   │   ├── Recommender.cpp
│   │   └── Recommender.h
│   ├── core/
│   │   ├── Graph.cpp
│   │   ├── Graph.h
│   │   └── Utils.h
│   ├── evaluation/
│   │   ├── Metrics.cpp
│   │   └── Metrics.h
│   └── viz/
│       ├── Visualizer.cpp
│       └── Visualizer.h
└── tests/
    ├── test_algorithms.cpp
    ├── test_all.cpp
    ├── test_chinese_whispers.sh
    ├── test_cpm.sh
    └── test_graph.cpp
```

---

## 💻 Development

### Build System
```bash
make            # Compile the project
make clean      # Remove build files
make test       # Run tests
make help       # Show build options
```

### Adding New Algorithms
1. Create header/implementation files in `src/algorithms/`
2. Add to `Makefile` compilation
3. Integrate in `main.cpp` command handler
4. Update documentation

---

##  Documentation

For detailed information, see the `docs/` directory:
- **ALGORITHMS.md** - In-depth algorithm explanations with complexity analysis
- **API.md** - Complete code API reference
- **USAGE.md** - Extended usage examples and tutorials

---

## 🧪 Testing

### Run All Tests
```bash
./run_tests.sh
```

### Automated Centrality Analysis
For comprehensive centrality testing across all datasets:

```bash
# Make scripts executable
chmod +x *.sh *.py

# Run complete centrality analysis pipeline
./run_complete_analysis.sh
```

This automated pipeline will:
- Test all centrality measures on all datasets
- Generate individual CSV files for each dataset
- Create comparison tables across datasets  
- Generate visualizations (if Python is available)

#### Individual Centrality Test Scripts
```bash
# Test centrality on all datasets
./test_centrality.sh

# Generate comparison table
./generate_comparison.sh

# Create visualizations (requires Python + matplotlib)
python3 visualize_centrality.py
```

### Run Individual Algorithm Tests
```bash
# Small graph (34 nodes) - Fast testing
./social_network load_compare datasets/karate.txt

# Medium graph (~250 edges) - Community detection
./social_network labelprop datasets/lesmis_numeric.txt

# Large graph (~88k edges) - Scalability testing
./social_network load_bfs datasets/facebook.txt

# Directed graph - Link analysis
./social_network hits_directed datasets/political_blogs.txt

# k-Truss on various graphs
./social_network ktruss datasets/karate.txt 3
./social_network ktruss_all datasets/lesmis_numeric.txt

# Ego-network expansion
./social_network egonet datasets/karate.txt 0
./social_network egonet_all datasets/facebook.txt
```

---

## 📊 Visualization

### Export to Graphviz Format
```bash
./social_network export graph.dot
```

### Generate PNG Image
```bash
dot -Tpng graph.dot -o graph.png
```

### Other Export Formats
```bash
dot -Tsvg graph.dot -o graph.svg    # SVG vector format
dot -Tpdf graph.dot -o graph.pdf    # PDF document
```

---

## 📈 Performance Notes

### Algorithm Complexity
- **BFS/DFS**: O(V + E) - Linear in vertices and edges
- **DSU**: O(E × α(V)) - Near-linear with inverse Ackermann function
- **Label Propagation**: O(I × E) - I iterations over edges
- **HITS**: O(I × E) - I iterations over edges
- **k-Truss**: O(E^1.5) - Depends on triangle counting
- **Ego-Net**: O(k × E_local) - k iterations over local subgraph
- **Betweenness Centrality**: O(V × E) - All-pairs shortest paths computation
- **Closeness Centrality**: O(V × E) - BFS from each vertex

### Recommended Graph Sizes
- **Small graphs** (< 1,000 nodes): All algorithms run instantly
- **Medium graphs** (1,000 - 10,000 nodes): All algorithms feasible
- **Large graphs** (> 10,000 nodes): 
  - BFS/DFS/DSU: Very fast
  - Label Propagation, HITS: Fast
  - k-Truss: Moderate (depends on density)
  - Ego-Net: Fast (local computation)
  - Centrality measures: Moderate to slow (depends on network density)

### Centrality Analysis Performance
Based on actual test results:

| Dataset | Nodes | Edges | Betweenness Time | Closeness Time | Avg Betweenness | Max Betweenness | Avg Closeness | Max Closeness |
|---------|-------|-------|------------------|----------------|-----------------|-----------------|---------------|---------------|
| Karate Club | 34 | 78 | ~50ms | ~12ms | 23.24 | 231.07 | 0.43 | 0.57 |
| Dolphins | 62 | 159 | ~100ms | ~25ms | 71.89 | 454.27 | 0.31 | 0.42 |
| Les Misérables | 77 | 254 | ~150ms | ~30ms | 62.36 | 1624.47 | 0.39 | 0.64 |
| Political Blogs | 1490 | 19025 | ~30s | ~5s | 1059.03 | 82410.30 | 0.37 | 1.00 |

---

## 🎯 Use Cases

### Community Detection
- **Label Propagation**: Fast, unsupervised community detection
- **k-Truss**: Finding dense, cohesive communities
- **Ego-Net**: Personal network analysis around individuals

### Link Analysis
- **HITS**: Identifying influential nodes and quality content
- **PageRank** (bonus): Web page ranking and importance

### Network Structure
- **BFS/DFS/DSU**: Understanding connectivity and components
- **Betweenness Centrality**: Finding bridge nodes and information bottlenecks
- **Closeness Centrality**: Identifying nodes with efficient reach to others

### Recommendation Systems
- **Ego-Net + HITS**: Friend recommendation
- **Community overlap**: Interest group suggestions

### Understanding Centrality Results

#### Betweenness Centrality
- **High scores**: Nodes that act as bridges between communities
- **Low scores**: Peripheral nodes or nodes within tight clusters
- **Range**: 0 to maximum possible (depends on network size)

#### Closeness Centrality  
- **High scores**: Nodes that can reach others quickly
- **Low scores**: Nodes on the periphery of the network
- **Range**: 0 to 1 (1 = perfectly central)

---

## 🐛 Troubleshooting

### Compilation Issues
```bash
# Clean and rebuild
make clean
make

# Check compiler version (requires C++11)
g++ --version
```

### File Not Found Errors
```bash
# Ensure dataset files are in correct location
ls datasets/

# Use absolute paths if needed
./social_network load /full/path/to/dataset.txt
```

### Memory Issues on Large Graphs
- Use BFS/DFS instead of k-Truss for very large graphs
- Process ego-networks instead of full graph
- Limit number of iterations for iterative algorithms

---

## 📝 Example Workflow

### Complete Analysis Pipeline
```bash
# 1. Compile
make clean && make

# 2. Load and explore
./social_network load datasets/karate.txt

# 3. Find connected components
./social_network load_compare datasets/karate.txt

# 4. Detect communities
./social_network labelprop datasets/karate.txt

# 5. Find influential nodes
./social_network hits datasets/karate.txt

# 6. Analyze centrality measures
./social_network centrality datasets/karate.txt

# 7. Export centrality results
./social_network centrality_csv datasets/karate.txt results/karate_centrality.csv

# 8. Analyze dense subgraphs
./social_network ktruss datasets/karate.txt 3

# 9. Explore ego networks
./social_network egonet datasets/karate.txt 0

# 10. Visualize
./social_network export results/karate_graph.dot
dot -Tpng results/karate_graph.dot -o results/karate.png
```

---

## 🤝 Contributing

This is an academic project for Advanced Algorithms and Data Structures course.

### Adding Features
1. Implement algorithm in `src/algorithms/`
2. Add command handler in `main.cpp`
3. Update Makefile
4. Add tests to `run_tests.sh`
5. Document in README and `docs/`

---

## 📚 References

### Algorithms
- **BFS/DFS**: Cormen et al., "Introduction to Algorithms"
- **Union-Find**: Tarjan, "Efficiency of a Good But Not Linear Set Union Algorithm"
- **Label Propagation**: Raghavan et al., "Near linear time algorithm to detect community structures"
- **HITS**: Kleinberg, "Authoritative sources in a hyperlinked environment"
- **k-Truss**: Cohen, "Trusses: Cohesive Subgraphs for Social Network Analysis"
- **Betweenness Centrality**: Freeman, L. C. (1977). "A set of measures of centrality based on betweenness"
- **Closeness Centrality**: Bavelas, A. (1950). "Communication patterns in task‐oriented groups"

### Datasets
- **Karate Club**: Zachary, "An information flow model for conflict"
- **Les Misérables**: Knuth, "The Stanford GraphBase"
- **Dolphins**: Lusseau et al., "The bottlenose dolphin community"
- **Facebook**: Leskovec & Mcauley, "Learning to discover social circles"
- **Political Blogs**: Adamic & Glance, "The political blogosphere"



---

##  Acknowledgments

- Course instructors and TAs
- NetworkX and SNAP for inspiration
- Open dataset providers
