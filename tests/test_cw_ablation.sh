#!/bin/bash

set -e

DATASET="datasets/karate.txt"
NUM_TRIALS=5

echo "🧪 Running Chinese Whispers Ablation Study test ..."
echo "📂 Dataset: $DATASET"
echo "🔄 Number of trials: $NUM_TRIALS"

if [ ! -f "./social_network" ]; then
  echo "❌ Error: social_network executable not found. Run 'make' first."
  exit 1
fi

mkdir -p results/tables

# Run the ablation study
./social_network cw_ablation "$DATASET" $NUM_TRIALS

CSV="results/tables/cw_ablation_karate.txt.csv"

if [ -f "$CSV" ]; then
  echo "✅ CSV file generated: $CSV"
  echo ""
  echo "Preview of results:"
  head -n 6 "$CSV"
else
  echo "❌ CSV file missing!"
  exit 1
fi

echo ""
echo "✅ Chinese Whispers ablation study test completed successfully!"
echo "💡 Use the CSV to analyze different variations"