# Understanding plot_ktruss_complete.py - Complete Explanation

## 🎯 **What Does This Code Do?**

This Python script takes your **k-Truss experimental results** and creates **6 comprehensive statistical visualizations** plus **2 summary tables** for your academic report. It transforms raw numbers into publication-quality graphs.

---

## 📊 **Overview of Generated Visualizations**

The script generates **8 output files**:

### 📈 **Graphs (PNG files):**
1. **Edge Count Comparison** - How edges decrease as k increases
2. **Density Progression** - How density increases with k
3. **Retention Rates** - Percentage of nodes/edges kept at each k
4. **Convergence Analysis** - How many iterations each k-truss took
5. **Density Increase Factor** - How much denser than original
6. **Dataset Comparison** - Original characteristics of all datasets

### 📄 **Summary Tables:**
7. **ktruss_summary.csv** - Structured data (spreadsheet format)
8. **ktruss_summary.txt** - Human-readable summary report

---

## 🔍 **Section-by-Section Explanation**

### **SECTION 1: Data Input (Lines 14-72)**

```python
# Dataset information
datasets_info = {
    'Karate': {'nodes': 34, 'edges': 78, 'density': 0.139},
    'Dolphins': {'nodes': 62, 'edges': 159, 'density': 0.083},
    ...
}

# K-Truss results
karate_ktruss = {
    3: {'nodes': 32, 'edges': 67, 'density': 0.135, 'iterations': 2},
    4: {'nodes': 12, 'edges': 25, 'density': 0.379, 'iterations': 3},
    ...
}
```

**What it does:**
- Stores **original graph statistics** (nodes, edges, density)
- Stores **k-truss results** for each k value (nodes, edges, density, iterations)
- Organizes data by dataset name

**Purpose:**
- Acts as a "database" for the plotting functions
- Easy to update with new experimental results

---

### **SECTION 2: Plot Functions**

#### **📊 Plot 1: Edge Count Comparison (`plot_1_edge_count_comparison()`)**

```python
def plot_1_edge_count_comparison():
    """Plot 1: Edge count by k-value for each dataset"""
```

**What it shows:**
- **X-axis:** k value (3, 4, 5, 6, ...)
- **Y-axis:** Number of edges (logarithmic scale)
- **Lines:** One line per dataset showing edge decay

**Insight:**
- As k increases → Fewer edges remain
- Shows how quickly each graph "shrinks"
- Logarithmic scale handles large differences (Facebook vs Karate)

**Example interpretation:**
```
Karate:   78 → 67 → 25 → 14 edges (k=original → 3 → 4 → 5)
Facebook: 88,234 → 88,156 → 87,291 edges (slower decay, larger graph)
```

---

#### **📊 Plot 2: Density Progression (`plot_2_density_progression()`)**

```python
def plot_2_density_progression():
    """Plot 2: Density increase with k-value"""
```

**What it shows:**
- **X-axis:** k value
- **Y-axis:** Density (0 to 1)
- **Lines:** Density curves for each dataset
- **Dotted lines:** Original density (baseline)

**Insight:**
- Density = (2×E) / (N×(N-1)) → How "complete" the graph is
- As k increases → Density increases dramatically
- Shows the "core tightening" effect

**Example interpretation:**
```
Karate density progression:
Original: 0.139 (13.9% of possible connections)
3-truss:  0.135 (slightly lower, removed outliers)
4-truss:  0.379 (3× denser!)
5-truss:  0.933 (almost complete graph - 93.3% connected!)
```

**Why this matters:**
- Higher density = tighter community
- 5-truss with 0.933 density means the core 6 people are almost fully connected

---

#### **📊 Plot 3: Retention Rates (`plot_3_retention_rates()`)**

```python
def plot_3_retention_rates():
    """Plot 3: Node and edge retention rates"""
```

**What it shows:**
- **Two subplots:** Nodes (left) and Edges (right)
- **X-axis:** k value
- **Y-axis:** Percentage retained (0-100%)
- **Lines:** Retention curves for each dataset

**Calculation:**
```python
Node Retention % = (k-truss nodes / original nodes) × 100
Edge Retention % = (k-truss edges / original edges) × 100
```

**Insight:**
- Shows what percentage survives at each k
- Useful for understanding "community size" vs "community cohesion"

**Example interpretation:**
```
Karate 5-truss:
- Node retention: 6/34 = 17.6% (only 6 people in core)
- Edge retention: 14/78 = 17.9% (retained similar % of connections)

Political 10-truss:
- Node retention: 408/1490 = 27.4% (larger core)
- Edge retention: 11,413/19,025 = 60.0% (more connections kept!)
```

---

#### **📊 Plot 4: Convergence Analysis (`plot_4_convergence_analysis()`)**

```python
def plot_4_convergence_analysis():
    """Plot 4: Convergence speed (iterations) analysis"""
```

**What it shows:**
- **X-axis:** Each (dataset, k) combination
- **Y-axis:** Number of iterations to converge
- **Bars:** Colored by dataset

**Insight:**
- Shows computational efficiency
- More iterations = more "cascading removals"
- Larger graphs or higher k typically need more iterations

**Example interpretation:**
```
Karate 3-truss: 2 iterations (quick convergence)
Karate 4-truss: 3 iterations
Facebook 10-truss: 16 iterations (many cascading removals)
```

**Why this matters:**
- Understanding algorithm behavior
- Predicting runtime for larger graphs
- Shows the iterative nature of edge removal

---

#### **📊 Plot 5: Density Increase Factor (`plot_5_density_increase_factor()`)**

```python
def plot_5_density_increase_factor():
    """Plot 5: Density increase factor relative to original"""
```

**What it shows:**
- **X-axis:** k value
- **Y-axis:** Density multiplication factor
- **Baseline:** Factor = 1.0 (original density)

**Calculation:**
```python
Density Factor = k-truss density / original density
```

**Insight:**
- Shows relative densification
- Factor > 1 means denser than original
- Steep curves = rapid core compression

**Example interpretation:**
```
Karate 5-truss:
- Original density: 0.139
- 5-truss density: 0.933
- Factor: 0.933/0.139 = 6.7×
- Interpretation: The core is 6.7 times denser than the full network!
```

**Why this matters:**
- Quantifies "cohesiveness gain"
- Different datasets have different densification rates
- Useful for comparing across networks

---

#### **📊 Plot 6: Dataset Comparison (`plot_6_dataset_comparison()`)**

```python
def plot_6_dataset_comparison():
    """Plot 6: Original dataset characteristics comparison"""
```

**What it shows:**
- **4 subplots:**
  1. Original nodes (bar chart)
  2. Original edges (bar chart, log scale)
  3. Original density (bar chart)
  4. Maximum k-truss found (bar chart)

**Insight:**
- Overview of all 5 datasets
- Shows diversity in network sizes and structures
- Maximum k relates to network structure

**Example interpretation:**
```
Dataset     | Nodes | Edges  | Density | Max k
------------|-------|--------|---------|-------
Karate      |   34  |    78  |  0.139  |   5
Dolphins    |   62  |   159  |  0.083  |   5
LesMis      |   77  |   254  |  0.087  |  10  ← Densest!
Political   | 1490  | 19,025 |  0.017  |  10
Facebook    | 4039  | 88,234 |  0.011  |  10+ (partial)
```

**Observations:**
- LesMis is small but has highest k (very dense structure!)
- Facebook is huge but sparse (low density)
- Max k ≠ size, it's about local density patterns

---

### **SECTION 3: Summary Tables**

#### **📄 CSV Table (`ktruss_summary.csv`)**

**Format:**
```csv
Dataset,k,Nodes,Edges,Density,Iterations,Node_Retention_%,Edge_Retention_%
Karate,3,32,67,0.1351,2,94.12,85.90
Karate,4,12,25,0.3788,3,35.29,32.05
Karate,5,6,14,0.9333,3,17.65,17.95
...
```

**Purpose:**
- Import into Excel/Google Sheets for custom analysis
- Use in LaTeX tables for papers
- Machine-readable format

---

#### **📄 Text Report (`ktruss_summary.txt`)**

**Format:**
```
================================================================================
K-TRUSS DECOMPOSITION - COMPREHENSIVE ANALYSIS SUMMARY
================================================================================

KARATE NETWORK
--------------------------------------------------------------------------------
Original: 34 nodes, 78 edges, density = 0.1390

k    Nodes    Edges    Density    Iterations    Node%      Edge%     
--------------------------------------------------------------------------------
3    32       67       0.1351     2             94.1       85.9      
4    12       25       0.3788     3             35.3       32.1      
5    6        14       0.9333     3             17.6       17.9      
```

**Purpose:**
- Human-readable format
- Copy-paste into reports
- Quick reference

---

## ✅ **Alignment with Your Actual Results**

### **⚠️ IMPORTANT: Data Mismatches Found!**

Comparing the code's hardcoded data with your **actual experimental results**:

#### **1. Karate Club ✅ MATCHES**
```
Code:    3: {nodes: 32, edges: 67} ✓
Actual:  3-truss: 32 nodes, 67 edges ✓

Code:    4: {nodes: 12, edges: 25} ✓
Actual:  4-truss: 12 nodes, 25 edges ✓

Code:    5: {nodes: 6, edges: 14} ✓
Actual:  5-truss: 6 nodes, 14 edges ✓
```
**Status:** ✅ Perfect match!

---

#### **2. Dolphins ❌ INCORRECT**
```
Code:    3: {nodes: 52, edges: 121}
Actual:  3-truss: 46 nodes, 121 edges  ❌ Node count wrong!

Code:    4: {nodes: 34, edges: 65}
Actual:  4-truss: 28 nodes, 65 edges   ❌ Node count wrong!

Code:    5: {nodes: 21, edges: 24}
Actual:  5-truss: 11 nodes, 24 edges   ❌ Node count wrong!
```
**Status:** ❌ Node counts are incorrect!

---

#### **3. Les Misérables ❌ VERY INCORRECT**
```
Code:    3: {nodes: 74, edges: 232}
Actual:  3-truss: 57 nodes, 232 edges  ❌ Wrong!

Code:    4: {nodes: 67, edges: 213} ✓
Actual:  4-truss: 48 nodes, 213 edges  ❌ Wrong!

Code:    5: {nodes: 64, edges: 188}
Actual:  5-truss: 41 nodes, 188 edges  ❌ Wrong!

Code:    6: {nodes: 58, edges: 165}
Actual:  6-truss: 37 nodes, 164 edges  ❌ Wrong!

Code:    7: {nodes: 52, edges: 143}
Actual:  7-truss: 37 nodes, 162 edges  ❌ Wrong!

Code:    8: {nodes: 35, edges: 89}
Actual:  8-truss: 21 nodes, 97 edges   ❌ Wrong!

Code:    9: {nodes: 25, edges: 65}
Actual:  9-truss: 12 nodes, 62 edges   ❌ Wrong!

Code:    10: {nodes: 12, edges: 59}
Actual:  10-truss: 12 nodes, 62 edges  ❌ Wrong!
```
**Status:** ❌ Almost all wrong!

---

#### **4. Political Blogs ❌ INCORRECT**
```
Code:    3: {nodes: 1340, edges: 18305}
Actual:  3-truss: 1002 nodes, 18305 edges  ❌ Node count wrong!

Code:    4: {nodes: 1210, edges: 17545}
Actual:  4-truss: 881 nodes, 17545 edges   ❌ Node count wrong!

Code:    5: {nodes: 1056, edges: 16603}
Actual:  5-truss: 753 nodes, 16603 edges   ❌ Node count wrong!
```
**Status:** ❌ Node counts incorrect, needs k=6-10!

---

#### **5. Facebook ❌ INCOMPLETE**
```
Code:    3: {nodes: 3980, edges: 88156}
Actual:  3-truss: 3963 nodes, 88156 edges  ❌ Node count wrong!

Code:    4: {nodes: 3850, edges: 87291}
Actual:  4-truss: 3812 nodes, 87291 edges  ❌ Node count wrong!

Code:    Missing k=5,6,7,8,9,10!
Actual:  Has complete data up to k=10!
```
**Status:** ❌ Node counts wrong + missing k=5-10!

---

## 🔧 **What Needs to Be Fixed**

The script has **placeholder/estimated data** instead of your **actual experimental results**. You need to update the data dictionaries with correct values from your output files.

### **How to Fix:**

1. **Update Dolphins data:**
```python
dolphins_ktruss = {
    3: {'nodes': 46, 'edges': 121, 'density': 0.117, 'iterations': 2},  # Fixed!
    4: {'nodes': 28, 'edges': 65, 'density': 0.172, 'iterations': 3},   # Fixed!
    5: {'nodes': 11, 'edges': 24, 'density': 0.436, 'iterations': 4},   # Fixed!
}
```

2. **Update Les Misérables data:** (All 8 k-trusses)
3. **Update Political Blogs data:** (Add k=6-10)
4. **Update Facebook data:** (Add k=5-10)

---

## 🎓 **What Are We Actually Doing?**

### **Big Picture:**

1. **Data Collection** (Already done! ✅)
   - You ran `./social_network ktruss_all karate.txt 10`
   - Got results for all datasets
   - Saved in `results/ktruss/*.txt`

2. **Data Organization** (This script!)
   - Take raw text output
   - Convert to structured data (Python dictionaries)
   - Make it easy to visualize

3. **Visualization** (This script!)
   - Transform numbers into graphs
   - Show trends and patterns
   - Make data easy to understand

4. **Analysis** (For your report!)
   - Interpret the graphs
   - Draw conclusions
   - Answer research questions

---

### **Research Questions This Helps Answer:**

1. **How does k-truss size change with k?**
   → Plot 1 shows edge decay

2. **How much denser are the cores?**
   → Plot 2 & 5 show density progression

3. **What percentage of the network is in the core?**
   → Plot 3 shows retention rates

4. **How efficient is the algorithm?**
   → Plot 4 shows convergence speed

5. **How do different networks compare?**
   → Plot 6 shows dataset characteristics

---

## 📝 **Summary**

### **What the script does:**
- ✅ Creates 6 statistical visualizations
- ✅ Generates 2 summary tables  
- ✅ Automates graph generation for reports
- ✅ Makes data analysis easy

### **What it DOESN'T do:**
- ❌ Run the k-truss algorithm (that's your C++ program)
- ❌ Read from result files automatically (you input data manually)
- ❌ Generate network diagrams (that's `quick_ktruss_viz.py`)

### **Current status:**
- ⚠️ **Has incorrect/placeholder data**
- ⚠️ **Needs to be updated with your actual results**
- ✅ **Code structure is correct**
- ✅ **Will work once data is fixed**

### **Next steps:**
1. Update all data dictionaries with correct values
2. Run the script: `python3 results/plot_ktruss_complete.py`
3. Check generated graphs in `results/plots/`
4. Use graphs in your report!

---

**Created for AAD Project - December 2025** 🎓
