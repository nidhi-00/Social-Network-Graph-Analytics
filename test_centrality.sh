#!/bin/bash

echo "🎯 CENTRALITY MEASURES TEST SUITE"
echo "================================="
echo "Testing on all available datasets..."
echo ""

# Create results directory if it doesn't exist
mkdir -p results/centrality_analysis
mkdir -p results/tables
mkdir -p results/visualizations

# Define datasets to test
datasets=("karate.txt" "dolphins_numeric.txt" "lesmis_numeric.txt" "political_blogs.txt")

# Colors for output
RED='\033[0;31m'
GREEN='\033[0;32m'
BLUE='\033[0;34m'
YELLOW='\033[1;33m'
NC='\033[0m' # No Color

echo -e "${BLUE}📊 TESTING INDIVIDUAL CENTRALITY MEASURES${NC}"
echo "=========================================="

for dataset in "${datasets[@]}"; do
    if [ -f "datasets/$dataset" ]; then
        echo ""
        echo -e "${YELLOW}Dataset: $dataset${NC}"
        echo "-------------------"
        
        echo -e "${GREEN}Testing Betweenness Centrality...${NC}"
        ./social_network betweenness datasets/$dataset
        
        echo -e "${GREEN}Testing Closeness Centrality...${NC}"
        ./social_network closeness datasets/$dataset
        
        echo -e "${GREEN}Exporting to CSV...${NC}"
        ./social_network centrality_csv datasets/$dataset results/centrality_analysis/${dataset%.txt}_centrality.csv
        
    else
        echo -e "${RED}❌ Dataset not found: datasets/$dataset${NC}"
    fi
done

echo ""
echo -e "${BLUE}📈 COMPREHENSIVE CENTRALITY COMPARISON${NC}"
echo "====================================="

for dataset in "${datasets[@]}"; do
    if [ -f "datasets/$dataset" ]; then
        echo ""
        echo -e "${YELLOW}Comprehensive Analysis: $dataset${NC}"
        echo "--------------------------------"
        ./social_network centrality datasets/$dataset
    fi
done

echo ""
echo -e "${GREEN}✅ TEST SUMMARY${NC}"
echo "=============="
echo "Generated CSV files:"
ls -la results/centrality_analysis/*.csv 2>/dev/null || echo "No CSV files generated"

echo ""
echo "Generated visualization files:"
ls -la results/visualizations/*centrality* 2>/dev/null || echo "No visualization files generated"

echo ""
echo -e "${BLUE}💡 USAGE EXAMPLES:${NC}"
echo "View results: cat results/centrality_analysis/karate_centrality.csv"
echo "Compare datasets: diff results/centrality_analysis/karate_centrality.csv results/centrality_analysis/dolphins_numeric_centrality.csv"
echo ""
echo -e "${GREEN}Test completed!${NC}"