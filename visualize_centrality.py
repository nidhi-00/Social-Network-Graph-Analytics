#!/usr/bin/env python3
"""
Centrality Analysis Visualization Script
Generates plots from centrality analysis results
"""

import pandas as pd
import matplotlib.pyplot as plt
import numpy as np
import os
import glob

def plot_centrality_distribution(csv_file, dataset_name):
    """Plot distribution of centrality measures for a dataset"""
    if not os.path.exists(csv_file):
        print(f"File not found: {csv_file}")
        return
    
    df = pd.read_csv(csv_file)
    
    fig, (ax1, ax2) = plt.subplots(1, 2, figsize=(12, 5))
    
    # Betweenness distribution
    ax1.hist(df['Betweenness'], bins=20, alpha=0.7, color='blue', edgecolor='black')
    ax1.set_title(f'Betweenness Centrality Distribution\n{dataset_name}')
    ax1.set_xlabel('Betweenness Centrality')
    ax1.set_ylabel('Frequency')
    ax1.grid(True, alpha=0.3)
    
    # Closeness distribution
    ax2.hist(df['Closeness'], bins=20, alpha=0.7, color='red', edgecolor='black')
    ax2.set_title(f'Closeness Centrality Distribution\n{dataset_name}')
    ax2.set_xlabel('Closeness Centrality')
    ax2.set_ylabel('Frequency')
    ax2.grid(True, alpha=0.3)
    
    plt.tight_layout()
    
    # Save plot
    os.makedirs('results/plots', exist_ok=True)
    plt.savefig(f'results/plots/{dataset_name}_centrality_dist.png', dpi=300, bbox_inches='tight')
    plt.close()
    
    print(f"✓ Generated distribution plot: results/plots/{dataset_name}_centrality_dist.png")

def plot_comparison_table(comparison_file):
    """Plot comparison across datasets"""
    if not os.path.exists(comparison_file):
        print(f"File not found: {comparison_file}")
        return
    
    df = pd.read_csv(comparison_file)
    
    # Create comparison plots
    fig, ((ax1, ax2), (ax3, ax4)) = plt.subplots(2, 2, figsize=(15, 12))
    
    datasets = df['Dataset']
    
    # Average Betweenness
    bars1 = ax1.bar(datasets, df['AvgBetweenness'], color='lightblue', edgecolor='navy')
    ax1.set_title('Average Betweenness Centrality by Dataset')
    ax1.set_ylabel('Average Betweenness')
    ax1.tick_params(axis='x', rotation=45)
    ax1.grid(True, alpha=0.3)
    
    # Average Closeness
    bars2 = ax2.bar(datasets, df['AvgCloseness'], color='lightcoral', edgecolor='darkred')
    ax2.set_title('Average Closeness Centrality by Dataset')
    ax2.set_ylabel('Average Closeness')
    ax2.tick_params(axis='x', rotation=45)
    ax2.grid(True, alpha=0.3)
    
    # Max Betweenness
    bars3 = ax3.bar(datasets, df['MaxBetweenness'], color='lightgreen', edgecolor='darkgreen')
    ax3.set_title('Maximum Betweenness Centrality by Dataset')
    ax3.set_ylabel('Maximum Betweenness')
    ax3.tick_params(axis='x', rotation=45)
    ax3.grid(True, alpha=0.3)
    
    # Max Closeness
    bars4 = ax4.bar(datasets, df['MaxCloseness'], color='plum', edgecolor='purple')
    ax4.set_title('Maximum Closeness Centrality by Dataset')
    ax4.set_ylabel('Maximum Closeness')
    ax4.tick_params(axis='x', rotation=45)
    ax4.grid(True, alpha=0.3)
    
    plt.tight_layout()
    plt.savefig('results/plots/centrality_comparison.png', dpi=300, bbox_inches='tight')
    plt.close()
    
    print("✓ Generated comparison plot: results/plots/centrality_comparison.png")

def main():
    print("🎨 CENTRALITY VISUALIZATION GENERATOR")
    print("===================================")
    
    # Create plots directory
    os.makedirs('results/plots', exist_ok=True)
    
    # Plot individual dataset distributions
    centrality_files = glob.glob('results/centrality_analysis/*_centrality.csv')
    
    for file in centrality_files:
        dataset_name = os.path.basename(file).replace('_centrality.csv', '')
        plot_centrality_distribution(file, dataset_name)
    
    # Plot comparison table
    comparison_file = 'results/analysis/centrality_comparison.csv'
    if os.path.exists(comparison_file):
        plot_comparison_table(comparison_file)
    else:
        print(f"Comparison file not found: {comparison_file}")
        print("Run ./generate_comparison.sh first")
    
    print("\n✅ All visualizations generated!")
    print("📁 Check results/plots/ directory")

if __name__ == "__main__":
    try:
        main()
    except ImportError as e:
        print("❌ Missing required libraries. Install with:")
        print("pip install pandas matplotlib numpy")
        print(f"Error: {e}")
    except Exception as e:
        print(f"❌ Error: {e}")