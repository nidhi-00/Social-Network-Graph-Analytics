#!/bin/bash
set -e

DATASET="datasets/karate.txt"
K=3

echo "🧪 Running Clique Percolation Method (CPM) test ..."
echo "📂 Dataset: $DATASET, k=$K"

if [ ! -f "./social_network" ]; then
  echo "❌ Error: social_network executable not found. Run 'make' first."
  exit 1
fi

./social_network cpm "$DATASET" "$K"

CSV="results/tables/cpm_karate.txt.csv"
DOT="results/visualizations/cpm_karate.txt.dot"

if [ -f "$CSV" ]; then
  echo "✅ CPM CSV file generated: $CSV"
else
  echo "❌ CPM CSV file missing!"
fi

if [ -f "$DOT" ]; then
  echo "✅ CPM DOT file generated: $DOT"
else
  echo "❌ CPM DOT file missing!"
fi

echo "💡 To visualize: dot -Tpng $DOT -o results/visualizations/cpm_karate.png"
echo "✅ CPM test completed successfully!"
