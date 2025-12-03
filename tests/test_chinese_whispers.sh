#!/bin/bash
# =====================================================
# Test Script for Chinese Whispers Clustering Algorithm
# =====================================================

set -e  # Exit immediately if a command fails

DATASET="datasets/karate.txt"
OUT_CSV="results/tables/chinese_whispers_karate.txt.csv"
OUT_DOT="results/visualizations/chinese_whispers_karate.txt.dot"

echo "🧪 Running Chinese Whispers test on $DATASET ..."

# Ensure required directories exist
mkdir -p results/tables results/visualizations

# Run the algorithm
./social_network chinese_whispers "$DATASET" 10 42

# Check CSV output
if [ -f "$OUT_CSV" ]; then
    echo "✅ CSV file created: $OUT_CSV"
else
    echo "❌ CSV file not found!"
    exit 1
fi

# Check DOT file output
if [ -f "$OUT_DOT" ]; then
    echo "✅ DOT file created: $OUT_DOT"
else
    echo "❌ DOT file not found!"
    exit 1
fi

# Preview first few lines of CSV
echo "🔍 Preview of generated CSV:"
head -n 5 "$OUT_CSV"

echo "✅ Chinese Whispers test completed successfully!"
echo "💡 To visualize: dot -Tpng $OUT_DOT -o results/visualizations/chw_karate.png"
