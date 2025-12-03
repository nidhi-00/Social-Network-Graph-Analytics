#!/usr/bin/env python3
"""
Visual explanation of K-Truss algorithm with simple example
"""

import matplotlib.pyplot as plt
import matplotlib.patches as mpatches
from matplotlib.patches import FancyBboxPatch
import numpy as np

# Create figure with subplots
fig = plt.figure(figsize=(16, 10))

# ============================================================================
# VISUALIZATION 1: What is a Triangle?
# ============================================================================
ax1 = plt.subplot(2, 3, 1)
ax1.set_xlim(0, 10)
ax1.set_ylim(0, 10)
ax1.axis('off')
ax1.set_title('What is a Triangle?', fontsize=14, fontweight='bold', pad=20)

# Draw triangle
triangle = plt.Polygon([(2, 2), (8, 2), (5, 7)], fill=False, edgecolor='blue', linewidth=3)
ax1.add_patch(triangle)

# Add nodes
for x, y, label in [(2, 2, 'A'), (8, 2, 'B'), (5, 7, 'C')]:
    circle = plt.Circle((x, y), 0.4, color='lightblue', ec='black', linewidth=2)
    ax1.add_patch(circle)
    ax1.text(x, y, label, ha='center', va='center', fontweight='bold', fontsize=12)

# Add text
ax1.text(5, 0.5, 'Triangle: 3 nodes all connected\nEdges: A-B, B-C, C-A', 
         ha='center', fontsize=10, bbox=dict(boxstyle='round', facecolor='wheat'))

# ============================================================================
# VISUALIZATION 2: Edge in Multiple Triangles
# ============================================================================
ax2 = plt.subplot(2, 3, 2)
ax2.set_xlim(0, 10)
ax2.set_ylim(0, 10)
ax2.axis('off')
ax2.set_title('Edge in Multiple Triangles', fontsize=14, fontweight='bold', pad=20)

# Draw diamond shape
positions = {'1': (5, 8), '2': (2, 5), '3': (8, 5), '4': (5, 2)}

# Draw all edges
edges = [('1', '2'), ('1', '3'), ('2', '3'), ('2', '4'), ('3', '4')]
for n1, n2 in edges:
    x1, y1 = positions[n1]
    x2, y2 = positions[n2]
    if (n1, n2) == ('1', '2') or (n1, n2) == ('2', '1'):
        ax2.plot([x1, x2], [y1, y2], 'r-', linewidth=4, alpha=0.7, label='Edge 1-2')
    else:
        ax2.plot([x1, x2], [y1, y2], 'gray', linewidth=2, alpha=0.5)

# Add nodes
for label, (x, y) in positions.items():
    circle = plt.Circle((x, y), 0.4, color='lightblue', ec='black', linewidth=2)
    ax2.add_patch(circle)
    ax2.text(x, y, label, ha='center', va='center', fontweight='bold', fontsize=12)

# Add text
ax2.text(5, 0.5, 'Edge 1-2 is in 2 triangles:\n(1-2-3) and (1-2-4 via others)', 
         ha='center', fontsize=9, bbox=dict(boxstyle='round', facecolor='wheat'))

# ============================================================================
# VISUALIZATION 3: K-Truss Definition
# ============================================================================
ax3 = plt.subplot(2, 3, 3)
ax3.set_xlim(0, 10)
ax3.set_ylim(0, 12)
ax3.axis('off')
ax3.set_title('K-Truss Definition', fontsize=14, fontweight='bold', pad=20)

# Text boxes
definitions = [
    ("3-truss", "Every edge in ≥ 1 triangle", "lightgreen"),
    ("4-truss", "Every edge in ≥ 2 triangles", "lightblue"),
    ("5-truss", "Every edge in ≥ 3 triangles", "orange"),
    ("k-truss", "Every edge in ≥ (k-2) triangles", "pink")
]

y_pos = 10
for k_name, definition, color in definitions:
    box = FancyBboxPatch((1, y_pos-0.8), 8, 1.2, boxstyle="round,pad=0.1", 
                         edgecolor='black', facecolor=color, linewidth=2)
    ax3.add_patch(box)
    ax3.text(5, y_pos-0.2, f"{k_name}:", ha='center', fontweight='bold', fontsize=11)
    ax3.text(5, y_pos-0.6, definition, ha='center', fontsize=9)
    y_pos -= 2

ax3.text(5, 0.5, '💡 Higher k = Denser subgraph', ha='center', fontsize=11, 
         fontweight='bold', color='darkred')

# ============================================================================
# VISUALIZATION 4: Algorithm Flow
# ============================================================================
ax4 = plt.subplot(2, 3, 4)
ax4.set_xlim(0, 10)
ax4.set_ylim(0, 10)
ax4.axis('off')
ax4.set_title('K-Truss Algorithm Flow', fontsize=14, fontweight='bold', pad=20)

# Flow boxes
steps = [
    (8, "Start with full graph"),
    (6.5, "Count triangles for each edge"),
    (5, "Remove edges with < (k-2) triangles"),
    (3.5, "Repeat until no changes"),
    (2, "Result = k-truss subgraph")
]

y_start = 8.5
for i, (y_offset, text) in enumerate(steps):
    if i < len(steps) - 1:
        box_color = 'lightblue'
    else:
        box_color = 'lightgreen'
    
    box = FancyBboxPatch((1, y_offset-0.4), 8, 0.8, boxstyle="round,pad=0.1", 
                         edgecolor='black', facecolor=box_color, linewidth=2)
    ax4.add_patch(box)
    ax4.text(5, y_offset, f"{i+1}. {text}", ha='center', va='center', fontsize=9)
    
    if i < len(steps) - 1:
        ax4.arrow(5, y_offset-0.5, 0, -0.8, head_width=0.3, head_length=0.2, 
                 fc='black', ec='black')

# ============================================================================
# VISUALIZATION 5: Example - Karate Club Results
# ============================================================================
ax5 = plt.subplot(2, 3, 5)
ax5.set_xlim(0, 10)
ax5.set_ylim(0, 10)
ax5.axis('off')
ax5.set_title('Example: Karate Club Network', fontsize=14, fontweight='bold', pad=20)

# Bar chart data
k_values = ['Original', '3-truss', '4-truss', '5-truss']
nodes = [34, 32, 12, 6]
edges = [78, 67, 25, 14]

x_pos = [1.5, 3.5, 5.5, 7.5]
bar_width = 0.6

for i, (x, k, n, e) in enumerate(zip(x_pos, k_values, nodes, edges)):
    # Nodes bar
    height_n = n / 34 * 3  # Scale to fit
    rect_n = plt.Rectangle((x-0.25, 2), 0.2, height_n, facecolor='steelblue', 
                           edgecolor='black', linewidth=1)
    ax5.add_patch(rect_n)
    ax5.text(x-0.15, 2+height_n+0.2, f'{n}', ha='center', fontsize=8)
    
    # Edges bar
    height_e = e / 78 * 3
    rect_e = plt.Rectangle((x+0.05, 2), 0.2, height_e, facecolor='coral', 
                           edgecolor='black', linewidth=1)
    ax5.add_patch(rect_e)
    ax5.text(x+0.15, 2+height_e+0.2, f'{e}', ha='center', fontsize=8)
    
    # Label
    ax5.text(x, 1.5, k, ha='center', fontsize=8, rotation=0)

# Legend
ax5.text(2, 6.5, '■ Nodes', color='steelblue', fontsize=10, fontweight='bold')
ax5.text(2, 6, '■ Edges', color='coral', fontsize=10, fontweight='bold')

# Observation
ax5.text(5, 0.5, '📊 Size decreases, Density increases', 
         ha='center', fontsize=10, fontweight='bold', 
         bbox=dict(boxstyle='round', facecolor='yellow', alpha=0.5))

# ============================================================================
# VISUALIZATION 6: Key Insights
# ============================================================================
ax6 = plt.subplot(2, 3, 6)
ax6.set_xlim(0, 10)
ax6.set_ylim(0, 10)
ax6.axis('off')
ax6.set_title('Key Insights', fontsize=14, fontweight='bold', pad=20)

insights = [
    ("🎯", "Finds dense subgraphs"),
    ("👥", "Identifies cohesive communities"),
    ("📈", "Higher k → smaller, denser core"),
    ("🔄", "Iterative until convergence"),
    ("⚡", "Fast: O(E^1.5) for sparse graphs"),
    ("📊", "Hierarchical: 3⊃4⊃5⊃6-truss")
]

y_pos = 9
for emoji, text in insights:
    ax6.text(1, y_pos, emoji, fontsize=16, ha='left')
    ax6.text(2.5, y_pos, text, fontsize=10, ha='left', va='center')
    y_pos -= 1.4

# Footer
ax6.text(5, 0.5, '✨ K-Truss finds the "core" of networks ✨', 
         ha='center', fontsize=11, fontweight='bold', style='italic',
         bbox=dict(boxstyle='round', facecolor='lightgreen', alpha=0.7))

# ============================================================================
# Main title
# ============================================================================
fig.suptitle('K-Truss Algorithm - Visual Explanation', 
            fontsize=18, fontweight='bold', y=0.98)

plt.tight_layout(rect=[0, 0, 1, 0.97])
plt.savefig('/home/user/aad_pj/docs/ktruss_visual_explanation.png', 
           dpi=300, bbox_inches='tight', facecolor='white')
print("✓ Saved: docs/ktruss_visual_explanation.png")
plt.close()

print("\n" + "="*60)
print("VISUAL EXPLANATION CREATED!")
print("="*60)
print("Check: docs/ktruss_visual_explanation.png")
print("\nThis diagram shows:")
print("  1. What triangles are")
print("  2. Edges in multiple triangles")
print("  3. K-truss definitions")
print("  4. Algorithm flow")
print("  5. Real example (Karate Club)")
print("  6. Key insights")
print("="*60)
