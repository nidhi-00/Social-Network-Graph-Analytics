# 📚 COMMAND REFERENCE: How to Run All Algorithms on 4 Datasets

## 🎯 Quick Start

### Option 1: Run Everything at Once (Recommended)
```bash
chmod +x RUN_ALL_ALGORITHMS.sh
./RUN_ALL_ALGORITHMS.sh
```

### Option 2: Run Individual Algorithms (Manual)
Use the commands below for specific algorithms.

---

## 📊 Your 4 Datasets
1. **Karate Club**: `datasets/karate.txt` (34 nodes, 78 edges)
2. **Dolphins**: `datasets/dolphins_numeric.txt` (62 nodes, 159 edges)
3. **Les Misérables**: `datasets/lesmis_numeric.txt` (77 nodes, 254 edges)
4. **Facebook**: `datasets/facebook.txt` (4039 nodes, 88234 edges)

---

## 🔥 Algorithm Commands


cd /home/user/aad_pj

./social_network load_compare datasets/karate.txt
./social_network load_compare datasets/dolphins_numeric.txt
./social_network load_compare datasets/lesmis_numeric.txt
./social_network load_compare datasets/facebook.txt


# Create results directory
mkdir -p results/core_algorithms

# Run comparisons and save output
./social_network load_compare datasets/karate.txt > results/core_algorithms/karate_compare.txt
./social_network load_compare datasets/dolphins_numeric.txt > results/core_algorithms/dolphins_compare.txt
./social_network load_compare datasets/lesmis_numeric.txt > results/core_algorithms/lesmis_compare.txt
./social_network load_compare datasets/facebook.txt > results/core_algorithms/facebook_compare.txt

# View results
cat results/core_algorithms/karate_compare.txt


### 1️⃣ K-TRUSS DECOMPOSITION
**What it does**: Finds dense subgraphs where every edge is in at least (k-2) triangles

```bash
# Karate Club
./social_network ktruss datasets/karate.txt 10

# Dolphins
./social_network ktruss datasets/dolphins_numeric.txt 10

# Les Misérables
./social_network ktruss datasets/lesmis_numeric.txt 10

# Facebook
./social_network ktruss datasets/facebook.txt 10
```

**Output**: Shows k-truss levels (k=3, 4, 5...) with nodes, edges, and density for each level.

---

### 2️⃣ LABEL PROPAGATION (Community Detection)
**What it does**: Detects communities where nodes are densely connected

```bash
# Karate Club
./social_network labelprop datasets/karate.txt

# Dolphins
./social_network labelprop datasets/dolphins_numeric.txt

# Les Misérables
./social_network labelprop datasets/lesmis_numeric.txt

# Facebook
./social_network labelprop datasets/facebook.txt
```

**Output**: 
- Number of communities found
- Modularity score (quality: 0.3+ is good, 0.5+ is excellent)
- Community sizes
- Files: `results/visualizations/labelprop_*.dot` and `results/tables/labelprop_*.csv`

---

### 3️⃣ CLIQUE PERCOLATION METHOD (CPM)
**What it does**: Finds overlapping communities based on k-cliques

```bash
# Karate Club (k=3: triangles)
./social_network cpm datasets/karate.txt 3

# Karate Club (k=4: 4-cliques)
./social_network cpm datasets/karate.txt 4

# Dolphins (k=3)
./social_network cpm datasets/dolphins_numeric.txt 3

# Les Misérables (k=3)
./social_network cpm datasets/lesmis_numeric.txt 3

# Facebook (k=3) - Warning: May be slow!
./social_network cpm datasets/facebook.txt 3
```

**Note**: 
- k=3 = based on triangles (fast, good for all graphs)
- k=4 = based on 4-cliques (slower, better for dense graphs)
- k=5+ = very slow, only for small graphs

**Output**: CSV and DOT files in `results/tables/` and `results/visualizations/`

---

### 4️⃣ HITS ALGORITHM (Hubs & Authorities)
**What it does**: Identifies hub nodes (point to good content) and authority nodes (have good content)

```bash
# Karate Club
./social_network hits datasets/karate.txt

# Dolphins
./social_network hits datasets/dolphins_numeric.txt

# Les Misérables
./social_network hits datasets/lesmis_numeric.txt

# Facebook
./social_network hits datasets/facebook.txt
```

**Output**: 
- Top 10 hubs (best connectors)
- Top 10 authorities (most connected-to nodes)
- Convergence information

---

### 5️⃣ CHINESE WHISPERS (Alternative Community Detection)
**What it does**: Fast randomized community detection algorithm

```bash
# Karate Club (20 iterations)
./social_network chinese_whispers datasets/karate.txt 20

# Dolphins
./social_network chinese_whispers datasets/dolphins_numeric.txt 20

# Les Misérables
./social_network chinese_whispers datasets/lesmis_numeric.txt 20

# Facebook
./social_network chinese_whispers datasets/facebook.txt 20
```

**Parameters**: 
- `20` = number of iterations (default: 20)
- Optional seed: `./social_network chinese_whispers <file> 20 42` (for reproducibility)

---

### 6️⃣ EGO NETWORKS (Local Network Structure)
**What it does**: Analyzes the local neighborhood around a specific node

```bash
# Karate Club - Analyze leaders (node 0 and 33)
./social_network egonet datasets/karate.txt 0
./social_network egonet datasets/karate.txt 33

# Dolphins - Analyze node 0
./social_network egonet datasets/dolphins_numeric.txt 0

# Les Misérables - Analyze main character (node 0)
./social_network egonet datasets/lesmis_numeric.txt 0

# Facebook - Analyze any high-degree node
./social_network egonet datasets/facebook.txt 100
```

**Output**: 
- Ego network size
- Neighbors
- Internal edges
- Density of ego network

---

### 7️⃣ CENTRALITY MEASURES (Node Importance)
**What it does**: Measures node importance using multiple metrics

```bash
# Compare ALL centrality measures
./social_network centrality datasets/karate.txt
./social_network centrality datasets/dolphins_numeric.txt
./social_network centrality datasets/lesmis_numeric.txt

# Export to CSV (for analysis)
./social_network centrality_csv datasets/karate.txt results/karate_centrality.csv

# Calculate correlation between centrality measures
./social_network centrality_corr datasets/karate.txt
```

**Individual centrality commands**:
```bash
# Degree Centrality (connection count)
./social_network degree datasets/karate.txt

# Betweenness Centrality (bridge nodes)
./social_network betweenness datasets/karate.txt

# Closeness Centrality (central nodes)
./social_network closeness datasets/karate.txt
```

**Warning**: Betweenness centrality on Facebook is VERY slow (hours). Skip it for large graphs.

---

### 8️⃣ PAGERANK (Bonus)
**What it does**: Google's algorithm for ranking node importance

```bash
# Karate Club
./social_network pagerank datasets/karate.txt

# Dolphins
./social_network pagerank datasets/dolphins_numeric.txt

# Les Misérables
./social_network pagerank datasets/lesmis_numeric.txt

# Facebook
./social_network pagerank datasets/facebook.txt
```

**Output**: Top nodes ranked by PageRank score

---

### 9️⃣ RECOMMENDER SYSTEM (Bonus)
**What it does**: Recommends friend connections for a specific user

```bash
# Recommend friends for node 0 in Karate Club
./social_network recommender datasets/karate.txt 0

# Recommend friends for node 10 in Facebook
./social_network recommender datasets/facebook.txt 10
```

---

## 📁 Output Directory Structure

After running algorithms, your results will be in:

```
results/
├── ktruss/                    # K-Truss decompositions
├── labelprop/                 # Label Propagation results
├── cpm/                       # Clique Percolation results
├── hits/                      # HITS algorithm results
├── chinese_whispers/          # Chinese Whispers results
├── egonet/                    # Ego network analyses
├── centrality/                # Centrality measures
│   ├── *_centrality.txt      # Summary output
│   ├── *_centrality.csv      # CSV export
│   └── *_correlation.txt     # Correlation matrix
├── pagerank/                  # PageRank results
├── visualizations/            # DOT files for Graphviz
└── tables/                    # CSV exports for analysis
```

---

## 🎨 Visualizing Results

### Convert DOT files to images:
```bash
# Install Graphviz first
sudo apt-get install graphviz

# Convert to PNG
dot -Tpng results/visualizations/labelprop_karate.txt.dot -o karate_communities.png

# Convert to SVG (scalable)
dot -Tsvg results/visualizations/labelprop_karate.txt.dot -o karate_communities.svg
```

---

## ⚡ Performance Tips

### Fast algorithms (seconds):
- Label Propagation
- Chinese Whispers
- HITS
- Degree Centrality
- PageRank
- EgoNet

### Medium algorithms (minutes):
- K-Truss (up to k=10)
- CPM with k=3

### Slow algorithms (10+ minutes):
- CPM with k=4 on large graphs
- Betweenness Centrality on Facebook (HOURS!)
- Closeness Centrality on Facebook

**Recommendation**: For Facebook, skip betweenness/closeness centrality.

---

## 🐛 Troubleshooting

### If executable doesn't exist:
```bash
make clean
make
```

### If results directory missing:
```bash
mkdir -p results/{ktruss,labelprop,cpm,hits,chinese_whispers,egonet,centrality,pagerank,visualizations,tables}
```

### If algorithm crashes:
- Check file format (should be: `node1 node2` per line)
- Check for directed vs undirected (most expect undirected)
- Try smaller k values for CPM
- Reduce iterations for Chinese Whispers

---

## 📊 Example Workflow

```bash
# 1. Compile
make

# 2. Run all algorithms (easy mode)
chmod +x RUN_ALL_ALGORITHMS.sh
./RUN_ALL_ALGORITHMS.sh

# 3. OR run specific algorithm on specific dataset
./social_network labelprop datasets/karate.txt

# 4. Visualize results
dot -Tpng results/visualizations/labelprop_karate.txt.dot -o karate_communities.png

# 5. Analyze CSV outputs
cat results/tables/labelprop_karate.txt.csv
```

---

## 🎯 Which Algorithm for Which Task?

| Task | Best Algorithm | Command |
|------|---------------|---------|
| Find dense subgraphs | K-Truss | `ktruss` |
| Detect communities | Label Propagation | `labelprop` |
| Find overlapping communities | CPM | `cpm` |
| Rank important nodes | PageRank | `pagerank` |
| Find bridge nodes | Betweenness Centrality | `betweenness` |
| Find central nodes | Closeness Centrality | `closeness` |
| Find hubs | HITS | `hits` |
| Analyze local structure | EgoNet | `egonet` |
| Fast community detection | Chinese Whispers | `chinese_whispers` |

---

**Need help?** Run `./social_network` (no arguments) to see the full help menu!
