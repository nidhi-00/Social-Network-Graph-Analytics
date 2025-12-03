#!/bin/bash

###############################################################################
# COMPLETE LABEL PROPAGATION WORKFLOW
# 1. Runs Label Propagation on all datasets
# 2. Generates visualizations
###############################################################################

echo "╔════════════════════════════════════════════════════════════════╗"
echo "║     LABEL PROPAGATION: COMPLETE WORKFLOW                       ║"
echo "╚════════════════════════════════════════════════════════════════╝"
echo ""

# Create directories
mkdir -p results/labelprop
mkdir -p results/plots

cd /home/user/aad_pj

# ============================================================================
# STEP 1: RUN LABEL PROPAGATION ON ALL DATASETS
# ============================================================================
echo "═══════════════════════════════════════════════════════════════"
echo "STEP 1: Running Label Propagation Algorithm"
echo "═══════════════════════════════════════════════════════════════"

# Karate Club
echo ""
echo "📊 Running Label Propagation on Karate Club..."
./social_network labelprop datasets/karate.txt > results/labelprop/Karate_Club_labelprop.txt 2>&1
if [ $? -eq 0 ]; then
    echo "   ✅ Completed"
else
    echo "   ❌ Failed"
fi

# Dolphins
echo ""
echo "📊 Running Label Propagation on Dolphins..."
./social_network labelprop datasets/dolphins_numeric.txt > results/labelprop/Dolphins_labelprop.txt 2>&1
if [ $? -eq 0 ]; then
    echo "   ✅ Completed"
else
    echo "   ❌ Failed"
fi

# Les Misérables
echo ""
echo "📊 Running Label Propagation on Les Misérables..."
./social_network labelprop datasets/lesmis_numeric.txt > results/labelprop/Les_Misérables_labelprop.txt 2>&1
if [ $? -eq 0 ]; then
    echo "   ✅ Completed"
else
    echo "   ❌ Failed"
fi

# Facebook
echo ""
echo "📊 Running Label Propagation on Facebook..."
./social_network labelprop datasets/facebook.txt > results/labelprop/Facebook_labelprop.txt 2>&1
if [ $? -eq 0 ]; then
    echo "   ✅ Completed"
else
    echo "   ❌ Failed"
fi

# ============================================================================
# STEP 2: GENERATE VISUALIZATIONS
# ============================================================================
echo ""
echo "═══════════════════════════════════════════════════════════════"
echo "STEP 2: Generating Visualizations"
echo "═══════════════════════════════════════════════════════════════"
echo ""

cd results/plots
python3 visualize_labelprop.py

# ============================================================================
# SUMMARY
# ============================================================================
echo ""
echo "╔════════════════════════════════════════════════════════════════╗"
echo "║                    WORKFLOW COMPLETED                           ║"
echo "╚════════════════════════════════════════════════════════════════╝"
echo ""
echo "📁 Results saved in:"
echo "   - results/labelprop/          (Algorithm output)"
echo "   - results/tables/             (CSV exports)"
echo "   - results/visualizations/     (DOT files)"
echo "   - results/plots/              (PNG visualizations)"
echo ""
echo "📊 Generated Visualizations:"
echo "   1. karate_labelprop_communities.png"
echo "   2. dolphins_labelprop_communities.png"
echo "   3. lesmis_labelprop_communities.png"
echo "   4. facebook_labelprop_communities.png"
echo "   5. labelprop_community_sizes.png"
echo "   6. labelprop_modularity_comparison.png"
echo "   7. labelprop_summary_table.png"
echo ""
echo "✅ Done!"
