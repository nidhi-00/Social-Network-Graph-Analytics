#!/bin/bash

echo "📊 CENTRALITY COMPARISON TABLE GENERATOR"
echo "======================================="

# Create results directory
mkdir -p results/analysis

# Define datasets
datasets=("karate.txt" "dolphins_numeric.txt" "lesmis_numeric.txt" "political_blogs.txt")

# Create master comparison CSV
echo "Dataset,Nodes,Edges,AvgBetweenness,MaxBetweenness,AvgCloseness,MaxCloseness,TopBetweennessNode,TopClosenessNode" > results/analysis/centrality_comparison.csv

for dataset in "${datasets[@]}"; do
    if [ -f "datasets/$dataset" ]; then
        echo "Processing $dataset..."
        
        # Generate centrality data
        ./social_network centrality_csv datasets/$dataset results/analysis/temp_${dataset%.txt}.csv
        
        # Extract statistics using awk
        if [ -f "results/analysis/temp_${dataset%.txt}.csv" ]; then
            stats=$(awk -F',' '
                NR==1 {next}  # Skip header
                {
                    betweenness_sum += $2; closeness_sum += $3; count++
                    if($2 > max_betweenness) {max_betweenness = $2; top_bet_node = $1}
                    if($3 > max_closeness) {max_closeness = $3; top_close_node = $1}
                }
                END {
                    avg_bet = (count > 0) ? betweenness_sum/count : 0
                    avg_close = (count > 0) ? closeness_sum/count : 0
                    printf "%.6f,%.6f,%.6f,%.6f,%s,%s", avg_bet, max_betweenness, avg_close, max_closeness, top_bet_node, top_close_node
                }
            ' results/analysis/temp_${dataset%.txt}.csv)
            
            # Get graph stats
            graph_stats=$(./social_network load datasets/$dataset 2>&1 | grep -E "(Nodes:|Edges:)" | awk '{print $2}' | tr '\n' ',' | sed 's/,$//')
            
            # Add to comparison table
            echo "${dataset%.txt},$graph_stats,$stats" >> results/analysis/centrality_comparison.csv
            
            # Clean up temp file
            rm results/analysis/temp_${dataset%.txt}.csv
        fi
    fi
done

echo ""
echo "✅ Comparison table generated: results/analysis/centrality_comparison.csv"
echo ""
echo "📋 TABLE PREVIEW:"
echo "================"
cat results/analysis/centrality_comparison.csv | column -t -s ','

echo ""
echo "💡 You can now:"
echo "  - Import into Excel/LibreOffice: results/analysis/centrality_comparison.csv"
echo "  - View detailed results: ls results/centrality_analysis/"
echo "  - Generate plots with your favorite tool"