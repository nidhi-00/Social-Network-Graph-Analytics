#!/usr/bin/env python3
"""
Ego-Network Ablation Study Visualization Script
Generates comprehensive plots comparing different expansion strategies
"""

import pandas as pd
import matplotlib.pyplot as plt
import seaborn as sns
import numpy as np
import os

# Set style
sns.set_style("whitegrid")
plt.rcParams['figure.figsize'] = (12, 6)
plt.rcParams['font.size'] = 10

# ============================================================
#                 LOAD DATA
# ============================================================

print("Loading ego-network ablation data...")

karate = pd.read_csv("results/tables/egonet_ablation_karate.txt.csv")
blogs = pd.read_csv("results/tables/egonet_ablation_political_blogs.txt.csv")
facebook = pd.read_csv("results/tables/egonet_ablation_facebook.txt.csv")

datasets = {
    "Karate Club": karate,
    "Political Blogs": blogs,
    "Facebook": facebook
}

# Clean method names
for name, df in datasets.items():
    df["Method"] = df["Method"].str.replace('"', '')
    df["Dataset"] = name

# Combine all datasets
combined = pd.concat([df for df in datasets.values()], ignore_index=True)

# Create output directory
os.makedirs("results/plots/egonet_ablation", exist_ok=True)

print(f"✓ Loaded data for {len(datasets)} datasets")

# ============================================================
#      1. METHOD COMPARISON - MODULARITY ACROSS DATASETS
# ============================================================

print("\n1. Generating method comparison plots...")

fig, axes = plt.subplots(1, 3, figsize=(18, 5))

for idx, (name, df) in enumerate(datasets.items()):
    # Group by method and get average modularity
    method_groups = df.groupby("Method")["AvgModularity"].mean().sort_values(ascending=False)
    
    colors = ['#2ecc71', '#3498db', '#e74c3c', '#f39c12', '#9b59b6']
    axes[idx].barh(method_groups.index, method_groups.values, color=colors[:len(method_groups)])
    axes[idx].set_xlabel("Average Modularity", fontsize=11)
    axes[idx].set_title(f"{name}", fontsize=12, fontweight='bold')
    axes[idx].grid(axis='x', alpha=0.3)
    
    # Add value labels
    for i, v in enumerate(method_groups.values):
        axes[idx].text(v + 0.005, i, f'{v:.3f}', va='center', fontsize=9)

plt.tight_layout()
plt.savefig("results/plots/egonet_ablation/method_comparison_modularity.png", dpi=300, bbox_inches='tight')
print("✓ Saved: method_comparison_modularity.png")
plt.close()

# ============================================================
#      2. PARAMETER SENSITIVITY - DEPTH/THRESHOLD
# ============================================================

print("2. Generating parameter sensitivity plots...")

fig, axes = plt.subplots(2, 3, figsize=(18, 10))

for idx, (name, df) in enumerate(datasets.items()):
    # BFS Depth Sensitivity
    bfs_data = df[df["Method"] == "No Modularity Check (Pure BFS)"].copy()
    if not bfs_data.empty:
        axes[0, idx].plot(bfs_data["MaxDepth"], bfs_data["AvgModularity"], 
                         marker='o', linewidth=2, markersize=8, color='#3498db')
        axes[0, idx].set_xlabel("Max Depth", fontsize=11)
        axes[0, idx].set_ylabel("Avg Modularity", fontsize=11)
        axes[0, idx].set_title(f"{name} - BFS Depth Impact", fontweight='bold')
        axes[0, idx].grid(True, alpha=0.3)
    
    # Modularity Threshold Sensitivity
    baseline_data = df[df["Method"] == "Baseline (BFS + Modularity)"].copy()
    if not baseline_data.empty:
        axes[1, idx].plot(baseline_data["ModularityThreshold"], baseline_data["AvgModularity"],
                         marker='s', linewidth=2, markersize=8, color='#e74c3c')
        axes[1, idx].set_xlabel("Modularity Threshold", fontsize=11)
        axes[1, idx].set_ylabel("Avg Modularity", fontsize=11)
        axes[1, idx].set_title(f"{name} - Threshold Impact", fontweight='bold')
        axes[1, idx].grid(True, alpha=0.3)

plt.tight_layout()
plt.savefig("results/plots/egonet_ablation/parameter_sensitivity.png", dpi=300, bbox_inches='tight')
print("✓ Saved: parameter_sensitivity.png")
plt.close()

# ============================================================
#      3. NETWORK SIZE vs MODULARITY TRADEOFF
# ============================================================

print("3. Generating size-modularity tradeoff plots...")

fig, axes = plt.subplots(1, 3, figsize=(18, 5))

methods = combined["Method"].unique()
colors = sns.color_palette("husl", len(methods))
method_colors = dict(zip(methods, colors))

for idx, (name, df) in enumerate(datasets.items()):
    for method in df["Method"].unique():
        method_data = df[df["Method"] == method]
        axes[idx].scatter(method_data["AvgNetworkSize"], method_data["AvgModularity"],
                         label=method[:25], s=100, alpha=0.7, color=method_colors[method])
    
    axes[idx].set_xlabel("Average Network Size", fontsize=11)
    axes[idx].set_ylabel("Average Modularity", fontsize=11)
    axes[idx].set_title(f"{name} - Size vs Quality Tradeoff", fontweight='bold')
    axes[idx].legend(fontsize=8, loc='best')
    axes[idx].grid(True, alpha=0.3)

plt.tight_layout()
plt.savefig("results/plots/egonet_ablation/size_modularity_tradeoff.png", dpi=300, bbox_inches='tight')
print("✓ Saved: size_modularity_tradeoff.png")
plt.close()

# ============================================================
#      4. DENSITY ANALYSIS
# ============================================================

print("4. Generating density analysis plots...")

fig, axes = plt.subplots(1, 3, figsize=(18, 5))

for idx, (name, df) in enumerate(datasets.items()):
    method_density = df.groupby("Method")["AvgDensity"].mean().sort_values()
    
    axes[idx].barh(range(len(method_density)), method_density.values, 
                   color=plt.cm.viridis(np.linspace(0, 1, len(method_density))))
    axes[idx].set_yticks(range(len(method_density)))
    axes[idx].set_yticklabels([m[:30] for m in method_density.index], fontsize=9)
    axes[idx].set_xlabel("Average Density", fontsize=11)
    axes[idx].set_title(f"{name} - Network Density", fontweight='bold')
    axes[idx].grid(axis='x', alpha=0.3)

plt.tight_layout()
plt.savefig("results/plots/egonet_ablation/density_comparison.png", dpi=300, bbox_inches='tight')
print("✓ Saved: density_comparison.png")
plt.close()

# ============================================================
#      5. EXECUTION TIME COMPARISON
# ============================================================

print("5. Generating execution time comparison...")

fig, axes = plt.subplots(1, 3, figsize=(18, 5))

for idx, (name, df) in enumerate(datasets.items()):
    method_time = df.groupby("Method")["ExecutionTime(ms)"].mean().sort_values()
    
    colors = ['green' if t < 50 else 'orange' if t < 200 else 'red' for t in method_time.values]
    axes[idx].barh(method_time.index, method_time.values, color=colors)
    axes[idx].set_xlabel("Execution Time (ms)", fontsize=11)
    axes[idx].set_title(f"{name} - Computational Cost", fontweight='bold')
    axes[idx].grid(axis='x', alpha=0.3)
    
    # Log scale for better visibility if needed
    if method_time.max() > 1000:
        axes[idx].set_xscale('log')

plt.tight_layout()
plt.savefig("results/plots/egonet_ablation/execution_time.png", dpi=300, bbox_inches='tight')
print("✓ Saved: execution_time.png")
plt.close()

# ============================================================
#      6. COMPREHENSIVE HEATMAP - ALL METRICS
# ============================================================

print("6. Generating comprehensive heatmap...")

fig, axes = plt.subplots(1, 3, figsize=(20, 8))

metrics = ["AvgModularity", "AvgDensity", "AvgNetworkSize", "ExecutionTime(ms)"]

for idx, (name, df) in enumerate(datasets.items()):
    # Pivot table for heatmap
    pivot_data = df.groupby("Method")[metrics].mean()
    
    # Normalize each column for better visualization
    normalized = (pivot_data - pivot_data.min()) / (pivot_data.max() - pivot_data.min())
    
    sns.heatmap(normalized.T, annot=pivot_data.T, fmt='.3f', cmap='RdYlGn',
                cbar_kws={'label': 'Normalized Score'}, ax=axes[idx],
                xticklabels=[m[:20] for m in pivot_data.index], 
                yticklabels=["Modularity", "Density", "Size", "Time (ms)"])
    axes[idx].set_title(f"{name} - All Metrics", fontsize=12, fontweight='bold')
    axes[idx].set_xlabel("")
    plt.setp(axes[idx].get_xticklabels(), rotation=45, ha='right', fontsize=9)

plt.tight_layout()
plt.savefig("results/plots/egonet_ablation/comprehensive_heatmap.png", dpi=300, bbox_inches='tight')
print("✓ Saved: comprehensive_heatmap.png")
plt.close()

# ============================================================
#      7. EXPANSION STRATEGY COMPARISON (COMBINED)
# ============================================================

print("7. Generating combined strategy comparison...")

fig, axes = plt.subplots(2, 2, figsize=(16, 12))

# Modularity by method
method_mod = combined.groupby(["Method", "Dataset"])["AvgModularity"].mean().unstack()
method_mod.plot(kind='bar', ax=axes[0, 0], color=['#e74c3c', '#3498db', '#2ecc71'])
axes[0, 0].set_title("Average Modularity by Method", fontweight='bold', fontsize=12)
axes[0, 0].set_ylabel("Modularity")
axes[0, 0].set_xlabel("")
axes[0, 0].legend(title="Dataset", fontsize=9)
axes[0, 0].grid(axis='y', alpha=0.3)
plt.setp(axes[0, 0].get_xticklabels(), rotation=45, ha='right', fontsize=9)

# Network Size by method
method_size = combined.groupby(["Method", "Dataset"])["AvgNetworkSize"].mean().unstack()
method_size.plot(kind='bar', ax=axes[0, 1], color=['#e74c3c', '#3498db', '#2ecc71'])
axes[0, 1].set_title("Average Network Size by Method", fontweight='bold', fontsize=12)
axes[0, 1].set_ylabel("Network Size")
axes[0, 1].set_xlabel("")
axes[0, 1].legend(title="Dataset", fontsize=9)
axes[0, 1].grid(axis='y', alpha=0.3)
plt.setp(axes[0, 1].get_xticklabels(), rotation=45, ha='right', fontsize=9)

# Density by method
method_dens = combined.groupby(["Method", "Dataset"])["AvgDensity"].mean().unstack()
method_dens.plot(kind='bar', ax=axes[1, 0], color=['#e74c3c', '#3498db', '#2ecc71'])
axes[1, 0].set_title("Average Density by Method", fontweight='bold', fontsize=12)
axes[1, 0].set_ylabel("Density")
axes[1, 0].set_xlabel("")
axes[1, 0].legend(title="Dataset", fontsize=9)
axes[1, 0].grid(axis='y', alpha=0.3)
plt.setp(axes[1, 0].get_xticklabels(), rotation=45, ha='right', fontsize=9)

# Execution time by method
method_time = combined.groupby(["Method", "Dataset"])["ExecutionTime(ms)"].mean().unstack()
method_time.plot(kind='bar', ax=axes[1, 1], color=['#e74c3c', '#3498db', '#2ecc71'])
axes[1, 1].set_title("Average Execution Time by Method", fontweight='bold', fontsize=12)
axes[1, 1].set_ylabel("Time (ms)")
axes[1, 1].set_xlabel("")
axes[1, 1].legend(title="Dataset", fontsize=9)
axes[1, 1].grid(axis='y', alpha=0.3)
axes[1, 1].set_yscale('log')
plt.setp(axes[1, 1].get_xticklabels(), rotation=45, ha='right', fontsize=9)

plt.tight_layout()
plt.savefig("results/plots/egonet_ablation/combined_strategy_comparison.png", dpi=300, bbox_inches='tight')
print("✓ Saved: combined_strategy_comparison.png")
plt.close()

# ============================================================
#      8. DETAILED BREAKDOWN - INDIVIDUAL METHODS
# ============================================================

print("8. Generating individual method breakdown...")

for method in combined["Method"].unique():
    method_data = combined[combined["Method"] == method]
    
    fig, axes = plt.subplots(2, 2, figsize=(14, 10))
    fig.suptitle(f"Detailed Analysis: {method}", fontsize=14, fontweight='bold')
    
    # Create label combining parameters
    method_data["Label"] = method_data["Dataset"] + "\n(d=" + method_data["MaxDepth"].astype(str) + \
                           ", t=" + method_data["ModularityThreshold"].astype(str) + ")"
    
    # Modularity
    axes[0, 0].bar(range(len(method_data)), method_data["AvgModularity"], 
                   color=sns.color_palette("Set2", len(method_data)))
    axes[0, 0].set_xticks(range(len(method_data)))
    axes[0, 0].set_xticklabels(method_data["Label"], rotation=45, ha='right', fontsize=8)
    axes[0, 0].set_ylabel("Average Modularity")
    axes[0, 0].set_title("Modularity")
    axes[0, 0].grid(axis='y', alpha=0.3)
    
    # Network Size
    axes[0, 1].bar(range(len(method_data)), method_data["AvgNetworkSize"],
                   color=sns.color_palette("Set3", len(method_data)))
    axes[0, 1].set_xticks(range(len(method_data)))
    axes[0, 1].set_xticklabels(method_data["Label"], rotation=45, ha='right', fontsize=8)
    axes[0, 1].set_ylabel("Average Network Size")
    axes[0, 1].set_title("Network Size")
    axes[0, 1].grid(axis='y', alpha=0.3)
    
    # Density
    axes[1, 0].bar(range(len(method_data)), method_data["AvgDensity"],
                   color=sns.color_palette("Pastel1", len(method_data)))
    axes[1, 0].set_xticks(range(len(method_data)))
    axes[1, 0].set_xticklabels(method_data["Label"], rotation=45, ha='right', fontsize=8)
    axes[1, 0].set_ylabel("Average Density")
    axes[1, 0].set_title("Density")
    axes[1, 0].grid(axis='y', alpha=0.3)
    
    # Execution Time
    axes[1, 1].bar(range(len(method_data)), method_data["ExecutionTime(ms)"],
                   color=sns.color_palette("Dark2", len(method_data)))
    axes[1, 1].set_xticks(range(len(method_data)))
    axes[1, 1].set_xticklabels(method_data["Label"], rotation=45, ha='right', fontsize=8)
    axes[1, 1].set_ylabel("Execution Time (ms)")
    axes[1, 1].set_title("Computational Cost")
    axes[1, 1].grid(axis='y', alpha=0.3)
    
    plt.tight_layout()
    safe_name = method.replace(" ", "_").replace("(", "").replace(")", "").replace("+", "")[:40]
    plt.savefig(f"results/plots/egonet_ablation/method_{safe_name}.png", dpi=300, bbox_inches='tight')
    print(f"✓ Saved: method_{safe_name}.png")
    plt.close()

# ============================================================
#                 SUMMARY STATISTICS
# ============================================================

print("\n" + "="*60)
print("SUMMARY STATISTICS")
print("="*60)

for name, df in datasets.items():
    print(f"\n{name}:")
    print(f"  Best Modularity: {df['AvgModularity'].max():.4f} ({df.loc[df['AvgModularity'].idxmax(), 'Method']})")
    print(f"  Fastest Method: {df.loc[df['ExecutionTime(ms)'].idxmin(), 'Method']} ({df['ExecutionTime(ms)'].min():.0f} ms)")
    print(f"  Smallest Network: {df['AvgNetworkSize'].min():.1f} nodes")
    print(f"  Largest Network: {df['AvgNetworkSize'].max():.1f} nodes")

print("\n" + "="*60)
print("✅ ALL VISUALIZATIONS GENERATED SUCCESSFULLY!")
print("📁 Check: results/plots/egonet_ablation/")
print("="*60)
