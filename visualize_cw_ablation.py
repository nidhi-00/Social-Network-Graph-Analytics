import pandas as pd
import numpy as np
import matplotlib.pyplot as plt
import seaborn as sns
from sklearn.metrics import adjusted_rand_score, normalized_mutual_info_score
import os
import ast
import sys

# ============================================================
#                 LOAD ABLATION CSV
# ============================================================

if len(sys.argv) < 2:
    print("Usage: python3 visualize_cw_ablation.py <dataset_path>")
    exit(1)

dataset_path = sys.argv[1]                     # e.g., datasets/dolphins_numeric.txt
dataset = os.path.basename(dataset_path)       # dolphins_numeric.txt
FILE = f"results/tables/cw_ablation_{dataset}.csv"

print("Loading:", FILE)
df = pd.read_csv(FILE)

print("\n=== Loaded Ablation Data ===")
print(df.head())

# ============================================================
#              1. SEED STABILITY ANALYSIS
# ============================================================

seed_df = df[df["SECTION"] == "seed"]

# --- Modularity vs Seed ---
plt.figure(figsize=(8,5))
plt.scatter(seed_df["VALUE"], seed_df["MODULARITY"], s=80, color='blue')
plt.title("Seed Sensitivity – Modularity vs Seed")
plt.xlabel("Seed")
plt.ylabel("Modularity")
plt.grid(True)
plt.savefig("results/plots/cw_seed_stability.png", dpi=200)
print("✓ Saved: cw_seed_stability.png")

# --- NEW: Clusters vs Seed ---
plt.figure(figsize=(8,5))
plt.scatter(seed_df["VALUE"], seed_df["CLUSTERS"], s=80, color='red')
plt.title("Seed Sensitivity – Clusters vs Seed")
plt.xlabel("Seed")
plt.ylabel("Number of Clusters")
plt.grid(True)
plt.savefig("results/plots/cw_seed_clusters.png", dpi=200)
print("✓ Saved: cw_seed_clusters.png")

# ============================================================
#         2. NODE-ORDER VARIANCE ANALYSIS
# ============================================================

order_df = df[df["SECTION"] == "ordering"]

plt.figure(figsize=(8,5))
plt.scatter(order_df["VALUE"], order_df["CLUSTERS"], s=80, color='green')
plt.title("Node Order Sensitivity – Clusters vs Shuffle")
plt.xlabel("Shuffle Trial")
plt.ylabel("Cluster Count")
plt.grid(True)
plt.savefig("results/plots/cw_node_order_impact.png", dpi=200)
print("✓ Saved: cw_node_order_impact.png")

# ============================================================
#       3. ITERATION COUNT – STABILITY CURVE
# ============================================================

iters_df = df[df["SECTION"] == "iterations"].sort_values(by="VALUE")

# --- Modularity vs Iterations ---
plt.figure(figsize=(8,5))
plt.plot(iters_df["VALUE"], iters_df["MODULARITY"], marker='o', color='purple')
plt.title("Convergence – Modularity vs Iterations")
plt.xlabel("Iterations")
plt.ylabel("Modularity")
plt.grid(True)
plt.savefig("results/plots/cw_convergence_speed.png", dpi=200)
print("✓ Saved: cw_convergence_speed.png")

# --- NEW: Clusters vs Iterations ---
plt.figure(figsize=(8,5))
plt.plot(iters_df["VALUE"], iters_df["CLUSTERS"], marker='o', color='red')
plt.title("Cluster Stability – Clusters vs Iterations")
plt.xlabel("Iterations")
plt.ylabel("Number of Clusters")
plt.grid(True)
plt.savefig("results/plots/cw_iterations_clusters.png", dpi=200)
print("✓ Saved: cw_iterations_clusters.png")

# ============================================================
#            4. CONVERGENCE CURVE (label changes)
# ============================================================

conv_df = df[df["SECTION"] == "convergence"].sort_values(by="VALUE")

plt.figure(figsize=(8,5))
plt.plot(conv_df["VALUE"], conv_df["PARAM"].str.replace("iter=","").astype(int), 'o-r')
plt.title("Convergence Curve – Label Changes per Iteration")
plt.xlabel("Iteration")
plt.ylabel("Label Changes")
plt.grid(True)
plt.savefig("results/plots/cw_early_stopping.png", dpi=200)
print("✓ Saved: cw_early_stopping.png")

# ============================================================
#      5. TIE-BREAK STRATEGY COMPARISON
# ============================================================

tie_df = df[df["SECTION"] == "tie_strategy"].sort_values(by="VALUE")

# --- Modularity ---
plt.figure(figsize=(8,5))
plt.bar(["random", "min-label", "max-label"],
        tie_df["MODULARITY"], color=["blue","orange","red"])
plt.title("Tie-Break Strategy Impact – Modularity")
plt.ylabel("Modularity")
plt.grid(axis='y')
plt.savefig("results/plots/cw_strategy_comparison.png", dpi=200)
print("✓ Saved: cw_strategy_comparison.png")

# --- NEW: Clusters ---
plt.figure(figsize=(8,5))
plt.bar(["random", "min-label", "max-label"],
        tie_df["CLUSTERS"], color=["red","orange","purple"])
plt.title("Tie-Break Strategy Impact – Cluster Count")
plt.ylabel("Number of Clusters")
plt.grid(axis='y')
plt.savefig("results/plots/cw_strategy_clusters.png", dpi=200)
print("✓ Saved: cw_strategy_clusters.png")

# ============================================================
#      6. WEIGHTED vs UNWEIGHTED IMPACT
# ============================================================

w_df = df[df["SECTION"] == "weights"]

# --- Modularity ---
plt.figure(figsize=(6,5))
plt.bar(["unweighted", "weighted"], w_df["MODULARITY"], color=["gray","black"])
plt.title("Weighted vs Unweighted – Modularity")
plt.ylabel("Modularity")
plt.grid(axis='y')
plt.savefig("results/plots/cw_methods_comparison.png", dpi=200)
print("✓ Saved: cw_methods_comparison.png")

# --- NEW: Clusters ---
plt.figure(figsize=(6,5))
plt.bar(["unweighted", "weighted"], w_df["CLUSTERS"], color=["pink","red"])
plt.title("Weighted vs Unweighted – Cluster Count")
plt.ylabel("Number of Clusters")
plt.grid(axis='y')
plt.savefig("results/plots/cw_methods_clusters.png", dpi=200)
print("✓ Saved: cw_methods_clusters.png")

# ============================================================
#     7. QUALITY DISTRIBUTIONS
# ============================================================

plt.figure(figsize=(8,5))
sns.histplot(df[df["ENTROPY"] != "-"]["ENTROPY"].astype(float), bins=10, kde=True)
plt.title("Distribution of Entropy Across All Tests")
plt.xlabel("Entropy")
plt.ylabel("Frequency")
plt.grid(True)
plt.savefig("results/plots/cw_entropy_distribution.png", dpi=200)
print("✓ Saved: cw_entropy_distribution.png")

plt.figure(figsize=(8,5))
sns.histplot(df[df["CLUSTERS"] != "-"]["CLUSTERS"].astype(int), bins=10, kde=False)
plt.title("Distribution of Community Counts")
plt.xlabel("Clusters")
plt.ylabel("Frequency")
plt.grid(True)
plt.savefig("results/plots/cw_cluster_count_distribution.png", dpi=200)
print("✓ Saved: cw_cluster_count_distribution.png")

# ============================================================
#     8. ARI/NMI POST HOC ANALYSIS
# ============================================================

print("\n⚠ ARI/NMI not computed because ablation CSV does not include node-level labels.")
print("Label-based analysis added below.\n")

LABEL_DIR = "results/labels/"

if not os.path.exists(LABEL_DIR):
    print("❌ No label directory found. Run ablation again.")
else:
    print("Loading labels from:", LABEL_DIR)

    label_files = sorted([f for f in os.listdir(LABEL_DIR) if f.endswith(".txt")])
    labels = { f.replace(".txt",""):
               [int(x.strip()) for x in open(os.path.join(LABEL_DIR, f)).readlines()]
               for f in label_files }

    keys = list(labels.keys())
    n = len(keys)
    print(f"✓ Loaded {n} label sets.")

    ARI = np.zeros((n, n))
    NMI = np.zeros((n, n))

    for i in range(n):
        for j in range(n):
            ARI[i,j] = adjusted_rand_score(labels[keys[i]], labels[keys[j]])
            NMI[i,j] = normalized_mutual_info_score(labels[keys[i]], labels[keys[j]])

    # --- ARI Heatmap ---
    plt.figure(figsize=(14,12))
    sns.heatmap(ARI, cmap="viridis", xticklabels=keys, yticklabels=keys)
    plt.xticks(rotation=90)
    plt.title("ARI Similarity Matrix")
    plt.tight_layout()
    plt.savefig("results/plots/cw_ARI_matrix.png", dpi=220)
    print("✓ Saved: cw_ARI_matrix.png")

    # --- NMI Heatmap ---
    plt.figure(figsize=(14,12))
    sns.heatmap(NMI, cmap="plasma", xticklabels=keys, yticklabels=keys)
    plt.xticks(rotation=90)
    plt.title("NMI Similarity Matrix")
    plt.tight_layout()
    plt.savefig("results/plots/cw_NMI_matrix.png", dpi=220)
    print("✓ Saved: cw_NMI_matrix.png")

    # --- Distributions ---
    tri = np.triu_indices(n, 1)

    plt.figure(figsize=(8,5))
    plt.hist(ARI[tri], bins=20, color='blue')
    plt.title("ARI Distribution Across Runs")
    plt.xlabel("ARI")
    plt.ylabel("Frequency")
    plt.grid(True)
    plt.savefig("results/plots/cw_ARI_distribution.png", dpi=200)

    plt.figure(figsize=(8,5))
    plt.hist(NMI[tri], bins=20, color='red')
    plt.title("NMI Distribution Across Runs")
    plt.xlabel("NMI")
    plt.ylabel("Frequency")
    plt.grid(True)
    plt.savefig("results/plots/cw_NMI_distribution.png", dpi=200)

    print("✓ Saved ARI/NMI distributions.")
    print("=== ARI/NMI Analysis Complete ===")
