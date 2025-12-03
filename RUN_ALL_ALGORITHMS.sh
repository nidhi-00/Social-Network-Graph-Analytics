#!/bin/bash

###############################################################################
# RUN ALL ALGORITHMS ON 4 DATASETS
# This script runs all implemented algorithms on your datasets
###############################################################################

echo "╔════════════════════════════════════════════════════════════════╗"
echo "║     RUNNING ALL ALGORITHMS ON 4 DATASETS                       ║"
echo "╚════════════════════════════════════════════════════════════════╝"
echo ""

# Make sure results directories exist
mkdir -p results/ktruss
mkdir -p results/labelprop
mkdir -p results/cpm
mkdir -p results/hits
mkdir -p results/chinese_whispers
mkdir -p results/egonet
mkdir -p results/centrality
mkdir -p results/visualizations
mkdir -p results/tables

# Define datasets
DATASETS=(
    "datasets/karate.txt"
    "datasets/dolphins_numeric.txt"
    "datasets/lesmis_numeric.txt"
    "datasets/facebook.txt"
)

DATASET_NAMES=(
    "Karate Club"
    "Dolphins"
    "Les Misérables"
    "Facebook"
)

###############################################################################
# 1. K-TRUSS DECOMPOSITION
###############################################################################
echo ""
echo "═══════════════════════════════════════════════════════════════"
echo "1️⃣  K-TRUSS DECOMPOSITION"
echo "═══════════════════════════════════════════════════════════════"

for i in "${!DATASETS[@]}"; do
    dataset="${DATASETS[$i]}"
    name="${DATASET_NAMES[$i]}"
    
    echo ""
    echo "📊 Running K-Truss on: $name"
    echo "   Dataset: $dataset"
    
    ./social_network ktruss "$dataset" 10 > "results/ktruss/${name// /_}_ktruss.txt"
    
    if [ $? -eq 0 ]; then
        echo "   ✅ Completed: results/ktruss/${name// /_}_ktruss.txt"
    else
        echo "   ❌ Failed"
    fi
done

###############################################################################
# 2. LABEL PROPAGATION (Community Detection)
###############################################################################
echo ""
echo "═══════════════════════════════════════════════════════════════"
echo "2️⃣  LABEL PROPAGATION (Community Detection)"
echo "═══════════════════════════════════════════════════════════════"

for i in "${!DATASETS[@]}"; do
    dataset="${DATASETS[$i]}"
    name="${DATASET_NAMES[$i]}"
    
    echo ""
    echo "📊 Running Label Propagation on: $name"
    echo "   Dataset: $dataset"
    
    ./social_network labelprop "$dataset" > "results/labelprop/${name// /_}_labelprop.txt"
    
    if [ $? -eq 0 ]; then
        echo "   ✅ Completed: results/labelprop/${name// /_}_labelprop.txt"
    else
        echo "   ❌ Failed"
    fi
done

###############################################################################
# 3. CLIQUE PERCOLATION METHOD (k=3 and k=4)
###############################################################################
echo ""
echo "═══════════════════════════════════════════════════════════════"
echo "3️⃣  CLIQUE PERCOLATION METHOD (CPM)"
echo "═══════════════════════════════════════════════════════════════"

for i in "${!DATASETS[@]}"; do
    dataset="${DATASETS[$i]}"
    name="${DATASET_NAMES[$i]}"
    
    # k=3 (triangles)
    echo ""
    echo "📊 Running CPM (k=3) on: $name"
    echo "   Dataset: $dataset"
    
    ./social_network cpm "$dataset" 3 > "results/cpm/${name// /_}_cpm_k3.txt"
    
    if [ $? -eq 0 ]; then
        echo "   ✅ Completed: results/cpm/${name// /_}_cpm_k3.txt"
    else
        echo "   ❌ Failed"
    fi
    
    # k=4 (for smaller datasets)
    if [ "$name" != "Facebook" ]; then
        echo "📊 Running CPM (k=4) on: $name"
        ./social_network cpm "$dataset" 4 > "results/cpm/${name// /_}_cpm_k4.txt" 2>&1
        
        if [ $? -eq 0 ]; then
            echo "   ✅ Completed: results/cpm/${name// /_}_cpm_k4.txt"
        else
            echo "   ❌ Failed (expected for large/sparse graphs)"
        fi
    fi
done

###############################################################################
# 4. HITS ALGORITHM (Hubs and Authorities)
###############################################################################
echo ""
echo "═══════════════════════════════════════════════════════════════"
echo "4️⃣  HITS ALGORITHM (Hubs & Authorities)"
echo "═══════════════════════════════════════════════════════════════"

for i in "${!DATASETS[@]}"; do
    dataset="${DATASETS[$i]}"
    name="${DATASET_NAMES[$i]}"
    
    echo ""
    echo "📊 Running HITS on: $name"
    echo "   Dataset: $dataset"
    
    ./social_network hits "$dataset" > "results/hits/${name// /_}_hits.txt"
    
    if [ $? -eq 0 ]; then
        echo "   ✅ Completed: results/hits/${name// /_}_hits.txt"
    else
        echo "   ❌ Failed"
    fi
done

###############################################################################
# 5. CHINESE WHISPERS (Alternative Community Detection)
###############################################################################
echo ""
echo "═══════════════════════════════════════════════════════════════"
echo "5️⃣  CHINESE WHISPERS (Community Detection)"
echo "═══════════════════════════════════════════════════════════════"

for i in "${!DATASETS[@]}"; do
    dataset="${DATASETS[$i]}"
    name="${DATASET_NAMES[$i]}"
    
    echo ""
    echo "📊 Running Chinese Whispers on: $name"
    echo "   Dataset: $dataset"
    
    ./social_network chinese_whispers "$dataset" 20 > "results/chinese_whispers/${name// /_}_cw.txt"
    
    if [ $? -eq 0 ]; then
        echo "   ✅ Completed: results/chinese_whispers/${name// /_}_cw.txt"
    else
        echo "   ❌ Failed"
    fi
done

###############################################################################
# 6. EGO NETWORKS (Local Network Analysis)
###############################################################################
echo ""
echo "═══════════════════════════════════════════════════════════════"
echo "6️⃣  EGO NETWORKS (Local Structure)"
echo "═══════════════════════════════════════════════════════════════"

# For Karate: Analyze node 0 and 33 (the two faction leaders)
echo ""
echo "📊 Running EgoNet on Karate Club (node 0 and 33)"
./social_network egonet datasets/karate.txt 0 > results/egonet/Karate_egonet_node0.txt
./social_network egonet datasets/karate.txt 33 > results/egonet/Karate_egonet_node33.txt
echo "   ✅ Completed: Karate ego networks"

# For Dolphins: Analyze high-degree nodes
echo ""
echo "📊 Running EgoNet on Dolphins (node 0)"
./social_network egonet datasets/dolphins_numeric.txt 0 > results/egonet/Dolphins_egonet_node0.txt
echo "   ✅ Completed: Dolphins ego network"

# For Les Mis: Analyze central character (usually node 0 = Valjean)
echo ""
echo "📊 Running EgoNet on Les Misérables (node 0)"
./social_network egonet datasets/lesmis_numeric.txt 0 > results/egonet/LesMis_egonet_node0.txt
echo "   ✅ Completed: Les Misérables ego network"

###############################################################################
# 7. CENTRALITY MEASURES (Node Importance)
###############################################################################
echo ""
echo "═══════════════════════════════════════════════════════════════"
echo "7️⃣  CENTRALITY MEASURES (Node Importance)"
echo "═══════════════════════════════════════════════════════════════"

for i in "${!DATASETS[@]}"; do
    dataset="${DATASETS[$i]}"
    name="${DATASET_NAMES[$i]}"
    
    echo ""
    echo "📊 Running Centrality Analysis on: $name"
    echo "   Dataset: $dataset"
    
    # Run all centrality measures
    ./social_network centrality "$dataset" > "results/centrality/${name// /_}_centrality.txt"
    
    # Export to CSV
    ./social_network centrality_csv "$dataset" "results/centrality/${name// /_}_centrality.csv" > /dev/null 2>&1
    
    # Correlation matrix
    ./social_network centrality_corr "$dataset" > "results/centrality/${name// /_}_correlation.txt"
    
    if [ $? -eq 0 ]; then
        echo "   ✅ Completed: results/centrality/${name// /_}_*.txt/csv"
    else
        echo "   ❌ Failed"
    fi
done

###############################################################################
# 8. PAGERANK (Bonus)
###############################################################################
echo ""
echo "═══════════════════════════════════════════════════════════════"
echo "8️⃣  PAGERANK (Bonus - Node Ranking)"
echo "═══════════════════════════════════════════════════════════════"

for i in "${!DATASETS[@]}"; do
    dataset="${DATASETS[$i]}"
    name="${DATASET_NAMES[$i]}"
    
    echo ""
    echo "📊 Running PageRank on: $name"
    echo "   Dataset: $dataset"
    
    ./social_network pagerank "$dataset" > "results/pagerank/${name// /_}_pagerank.txt" 2>&1
    
    if [ $? -eq 0 ]; then
        echo "   ✅ Completed: results/pagerank/${name// /_}_pagerank.txt"
    else
        echo "   ❌ Failed"
    fi
done

###############################################################################
# SUMMARY
###############################################################################
echo ""
echo "╔════════════════════════════════════════════════════════════════╗"
echo "║                    ALL ALGORITHMS COMPLETED                     ║"
echo "╚════════════════════════════════════════════════════════════════╝"
echo ""
echo "📁 Results saved in:"
echo "   - results/ktruss/           (K-Truss decompositions)"
echo "   - results/labelprop/        (Label Propagation communities)"
echo "   - results/cpm/              (Clique Percolation communities)"
echo "   - results/hits/             (Hubs & Authorities)"
echo "   - results/chinese_whispers/ (Chinese Whispers communities)"
echo "   - results/egonet/           (Ego networks)"
echo "   - results/centrality/       (Centrality measures)"
echo "   - results/pagerank/         (PageRank scores)"
echo "   - results/visualizations/   (DOT files for Graphviz)"
echo "   - results/tables/           (CSV exports)"
echo ""
echo "✅ Done!"
