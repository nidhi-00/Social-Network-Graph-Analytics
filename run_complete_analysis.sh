#!/bin/bash

echo "🚀 COMPLETE CENTRALITY ANALYSIS PIPELINE"
echo "========================================"

# Check if binary exists
if [ ! -f "./social_network" ]; then
    echo "❌ Binary not found. Building project..."
    make clean && make
    if [ $? -ne 0 ]; then
        echo "❌ Build failed!"
        exit 1
    fi
fi

# Step 1: Run comprehensive tests
echo ""
echo "📊 Step 1: Running comprehensive centrality tests..."
chmod +x test_centrality.sh
./test_centrality.sh

# Step 2: Generate comparison table
echo ""
echo "📈 Step 2: Generating comparison table..."
chmod +x generate_comparison.sh
./generate_comparison.sh

# Step 3: Generate visualizations (if Python is available)
echo ""
echo "🎨 Step 3: Generating visualizations..."
if command -v python3 &> /dev/null; then
    chmod +x visualize_centrality.py
    python3 visualize_centrality.py
else
    echo "⚠️  Python3 not found. Skipping visualizations."
    echo "   Install Python and matplotlib to generate plots."
fi

# Step 4: Show summary
echo ""
echo "📋 ANALYSIS COMPLETE - SUMMARY"
echo "=============================="

if [ -d "results" ]; then
    echo "Generated files:"
    echo "📁 Individual CSV files:"
    ls results/centrality_analysis/*.csv 2>/dev/null | sed 's/^/   /'
    
    echo "📁 Comparison table:"
    ls results/analysis/*.csv 2>/dev/null | sed 's/^/   /'
    
    echo "📁 Visualizations:"
    ls results/plots/*.png 2>/dev/null | sed 's/^/   /' || echo "   (None generated - install Python/matplotlib)"
    
    echo ""
    echo "🔍 QUICK VIEW - Top centrality nodes per dataset:"
    echo "==============================================="
    
    for csv_file in results/centrality_analysis/*_centrality.csv; do
        if [ -f "$csv_file" ]; then
            dataset=$(basename "$csv_file" _centrality.csv)
            echo "📊 $dataset:"
            echo "   Top Betweenness:" $(head -n 20 "$csv_file" | tail -n +2 | sort -t',' -k2 -nr | head -n 1 | cut -d',' -f1,2)
            echo "   Top Closeness:" $(head -n 20 "$csv_file" | tail -n +2 | sort -t',' -k3 -nr | head -n 1 | cut -d',' -f1,3)
        fi
    done
else
    echo "❌ No results directory found"
fi

echo ""
echo "✅ Complete analysis finished!"
echo "💡 Next steps:"
echo "   - Review CSV files for detailed data"
echo "   - Import comparison table into spreadsheet software"
echo "   - Use visualizations for reports/presentations"