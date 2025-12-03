PS C:\Users\Lenovo\Desktop\AAD_pj-main> ./social_network hits_ablation datasets/political_blogs.txt                         
Γ£ô Graph loaded from datasets/political_blogs.txt                                                                          
  Nodes: 1490, Edges: 19025                                                                                                 

=======================================================
  HITS ABLATION & PERFORMANCE STUDY
  Dataset: political_blogs.txt
=======================================================
  Converged in 41 iterations

[Comparison] HITS Hubs vs. Degree Centrality (Top 20)
Rank | HITS Hub ID | Degree ID | Match?
-----|-------------|-----------|-------
   1 |         511 |       854 | Yes
   2 |         386 |       453 | Yes
   3 |         362 |       386 | Yes
   4 |         617 |       511 | Yes
   5 |          98 |       879 | Yes
   6 |         143 |       362 | Yes
   7 |          55 |      1100 | Yes
   8 |         453 |       999 | Yes
   9 |         643 |       523 | NO
  10 |          54 |       143 | Yes
  11 |         523 |      1383 | Yes
  12 |         117 |       934 | NO
  13 |         201 |        98 | Yes
  14 |         491 |       617 | NO
  15 |         416 |       979 | NO
  16 |          39 |       201 | Yes
  17 |         179 |        55 | NO
  18 |          13 |        39 | NO
  19 |         459 |        54 | NO
  20 |          71 |       899 | NO

-------------------------------------------------------
METRICS REPORT FOR PROPOSAL:
-------------------------------------------------------
1. Runtime (Complexity):     126 ms
2. Convergence Speed:        (See iteration log above)
3. Ablation Loss Metric:     40% Difference
   (Top-20 Similarity: 60%)
-------------------------------------------------------
INTERPRETATION: Low similarity. HITS successfully identified unique
structural hubs that simple popularity metrics missed.
=======================================================
PS C:\Users\Lenovo\Desktop\AAD_pj-main> 

PS C:\Users\Lenovo\Desktop\AAD_pj-main> ./social_network hits_ablation datasets/edges.txt          
Γ£ô Graph loaded from datasets/edges.txt
  Nodes: 1500, Edges: 786626

=======================================================
  HITS ABLATION & PERFORMANCE STUDY
  Dataset: edges.txt
=======================================================
  Converged in 9 iterations

[Comparison] HITS Hubs vs. Degree Centrality (Top 20)
Rank | HITS Hub ID | Degree ID | Match?
-----|-------------|-----------|-------
   1 |          30 |         9 | Yes
   2 |           9 |         2 | Yes
   3 |         110 |         3 | NO
   4 |          42 |        11 | NO
   5 |          58 |         6 | NO
   6 |          32 |         7 | Yes
   7 |          27 |        30 | Yes
   8 |          86 |        29 | NO
   9 |          76 |        17 | NO
  10 |          46 |         0 | Yes
  11 |          31 |        31 | Yes
  12 |         224 |        27 | NO
  13 |         184 |        22 | NO
  14 |         165 |        32 | NO
  15 |          29 |        12 | Yes
  16 |          90 |        46 | NO
  17 |         139 |         8 | NO
  18 |         148 |         5 | NO
  19 |         113 |         4 | NO
  20 |          52 |        37 | NO

-------------------------------------------------------
METRICS REPORT FOR PROPOSAL:
-------------------------------------------------------
1. Runtime (Complexity):     690 ms
2. Convergence Speed:        (See iteration log above)
3. Ablation Loss Metric:     65% Difference
   (Top-20 Similarity: 35%)
-------------------------------------------------------
INTERPRETATION: Low similarity. HITS successfully identified unique
structural hubs that simple popularity metrics missed.
=======================================================
PS C:\Users\Lenovo\Desktop\AAD_pj-main> cd -
cd : Cannot find path 'C:\Users\Lenovo\Desktop\AAD_pj-main\-' because it does not exist.
At line:1 char:1
+ cd -
+ ~~~~
    + CategoryInfo          : ObjectNotFound: (C:\Users\Lenovo\Desktop\AAD_pj-main\-:String) [Set-Location], ItemNotFoundE  
   xception
    + FullyQualifiedErrorId : PathNotFound,Microsoft.PowerShell.Commands.SetLocationCommand

PS C:\Users\Lenovo\Desktop\AAD_pj-main> cd .\src\
PS C:\Users\Lenovo\Desktop\AAD_pj-main\src> cd ..
PS C:\Users\Lenovo\Desktop\AAD_pj-main> cd .\datasets\
PS C:\Users\Lenovo\Desktop\AAD_pj-main\datasets> g++ ER.cpp ../src/core/Graph.cpp
PS C:\Users\Lenovo\Desktop\AAD_pj-main\datasets> ./a.exe
Γ£ô Generated Erdos-Renyi: 1500 nodes, 55786 edges (p=0.05)
Saved to edges.txt
PS C:\Users\Lenovo\Desktop\AAD_pj-main\datasets> g++ ER.cpp ../src/core/Graph.cpp
PS C:\Users\Lenovo\Desktop\AAD_pj-main\datasets> ./a.exe
Γ£ô Generated Erdos-Renyi: 1500 nodes, 11288 edges (p=0.01)
Saved to edges.txt
PS C:\Users\Lenovo\Desktop\AAD_pj-main\datasets> g++ ER.cpp ../src/core/Graph.cpp
PS C:\Users\Lenovo\Desktop\AAD_pj-main\datasets> ./a.exe
Γ£ô Generated Erdos-Renyi: 1500 nodes, 9277 edges (p=0.008)
Saved to edges.txt
PS C:\Users\Lenovo\Desktop\AAD_pj-main\datasets> cd .   
PS C:\Users\Lenovo\Desktop\AAD_pj-main\datasets> cd ..
PS C:\Users\Lenovo\Desktop\AAD_pj-main> ./social_network hits_ablation datasets/edges.txt
Γ£ô Graph loaded from datasets/edges.txt
  Nodes: 1500, Edges: 9277

=======================================================
  HITS ABLATION & PERFORMANCE STUDY
  Dataset: edges.txt
=======================================================
  Converged in 19 iterations

[Comparison] HITS Hubs vs. Degree Centrality (Top 20)
Rank | HITS Hub ID | Degree ID | Match?
-----|-------------|-----------|-------
   1 |          26 |        26 | Yes
   2 |         232 |       232 | Yes
   3 |         133 |       117 | Yes
   4 |          99 |       100 | Yes
   5 |         100 |         6 | Yes
   6 |         103 |       246 | NO
   7 |         124 |       108 | Yes
   8 |         388 |       133 | Yes
   9 |         246 |        49 | Yes
  10 |         117 |        99 | Yes
  11 |         148 |       288 | Yes
  12 |          27 |       366 | NO
  13 |         209 |       388 | Yes
  14 |         278 |        43 | NO
  15 |         482 |        84 | NO
  16 |           6 |       275 | Yes
  17 |         108 |        91 | Yes
  18 |         160 |       124 | NO
  19 |          42 |       209 | NO
  20 |         249 |       148 | NO

-------------------------------------------------------
METRICS REPORT FOR PROPOSAL:
-------------------------------------------------------
1. Runtime (Complexity):     42 ms
2. Convergence Speed:        (See iteration log above)
3. Ablation Loss Metric:     35% Difference
   (Top-20 Similarity: 65%)
-------------------------------------------------------
INTERPRETATION: Low similarity. HITS successfully identified unique
structural hubs that simple popularity metrics missed.
=======================================================
PS C:\Users\Lenovo\Desktop\AAD_pj-main> cd .\datasets\
PS C:\Users\Lenovo\Desktop\AAD_pj-main\datasets> g++ ER.cpp ../src/core/Graph.cpp
PS C:\Users\Lenovo\Desktop\AAD_pj-main\datasets> ./a.exe
Γ£ô Generated Erdos-Renyi: 1500 nodes, 9042 edges (p=0.008)
Saved to edges.txt
PS C:\Users\Lenovo\Desktop\AAD_pj-main\datasets> cd ..
PS C:\Users\Lenovo\Desktop\AAD_pj-main> ./social_network hits_ablation datasets/edges.txt
Γ£ô Graph loaded from datasets/edges.txt
  Nodes: 1500, Edges: 9042

=======================================================
  HITS ABLATION & PERFORMANCE STUDY
  Dataset: edges.txt
=======================================================
  Converged in 20 iterations

[Comparison] HITS Hubs vs. Degree Centrality (Top 20)
Rank | HITS Hub ID | Degree ID | Match?
-----|-------------|-----------|-------
   1 |         410 |        28 | Yes
   2 |         414 |        89 | Yes
   3 |          89 |        32 | Yes
   4 |         205 |       147 | NO
   5 |         147 |       410 | Yes
   6 |         249 |        81 | NO
   7 |          88 |       414 | NO
   8 |         176 |       161 | Yes
   9 |          28 |       117 | Yes
  10 |         513 |        20 | NO
  11 |         190 |        78 | Yes
  12 |          14 |       190 | NO
  13 |          74 |       463 | Yes
  14 |          81 |        74 | Yes
  15 |         193 |         0 | NO
  16 |         273 |        41 | NO
  17 |         161 |       132 | Yes
  18 |           2 |        48 | NO
  19 |          48 |        17 | Yes
  20 |          17 |       176 | Yes

-------------------------------------------------------
METRICS REPORT FOR PROPOSAL:
-------------------------------------------------------
1. Runtime (Complexity):     45 ms
2. Convergence Speed:        (See iteration log above)
3. Ablation Loss Metric:     40% Difference
   (Top-20 Similarity: 60%)
-------------------------------------------------------
INTERPRETATION: Low similarity. HITS successfully identified unique
structural hubs that simple popularity metrics missed.
=======================================================
PS C:\Users\Lenovo\Desktop\AAD_pj-main> cd .\datasets\
PS C:\Users\Lenovo\Desktop\AAD_pj-main\datasets> ./a.exe
Γ£ô Generated Erdos-Renyi: 1500 nodes, 8989 edges (p=0.008)
Saved to edges.txt
PS C:\Users\Lenovo\Desktop\AAD_pj-main\datasets> cd ..
PS C:\Users\Lenovo\Desktop\AAD_pj-main> ./social_network hits_ablation datasets/edges.txt
Γ£ô Graph loaded from datasets/edges.txt
  Nodes: 1500, Edges: 8989

=======================================================
  HITS ABLATION & PERFORMANCE STUDY
  Dataset: edges.txt
=======================================================
  Converged in 19 iterations

[Comparison] HITS Hubs vs. Degree Centrality (Top 20)
Rank | HITS Hub ID | Degree ID | Match?
-----|-------------|-----------|-------
   1 |         406 |       222 | Yes
   2 |         147 |        15 | Yes
   3 |          15 |       406 | Yes
   4 |          86 |       196 | Yes
   5 |         341 |       147 | NO
   6 |          35 |        35 | Yes
   7 |         222 |        97 | Yes
   8 |         540 |         9 | NO
   9 |         210 |        65 | Yes
  10 |         556 |        67 | NO
  11 |         503 |        85 | NO
  12 |         162 |        86 | NO
  13 |         416 |        88 | NO
  14 |         159 |        48 | NO
  15 |         389 |       210 | NO
  16 |         527 |        49 | NO
  17 |         236 |        33 | NO
  18 |         518 |        34 | NO
  19 |         141 |         1 | NO
  20 |         626 |       286 | NO

-------------------------------------------------------
METRICS REPORT FOR PROPOSAL:
-------------------------------------------------------
1. Runtime (Complexity):     43 ms
2. Convergence Speed:        (See iteration log above)
3. Ablation Loss Metric:     65% Difference
   (Top-20 Similarity: 35%)
-------------------------------------------------------
INTERPRETATION: Low similarity. HITS successfully identified unique
structural hubs that simple popularity metrics missed.
=======================================================
PS C:\Users\Lenovo\Desktop\AAD_pj-main> cd .\datasets\
PS C:\Users\Lenovo\Desktop\AAD_pj-main\datasets> g++ BA.cpp ../src/core/Graph.cpp
PS C:\Users\Lenovo\Desktop\AAD_pj-main\datasets> ./a.exe
Γ£ô Generated Barabasi-Albert: 1500 nodes, 7485 edges (m=5)
Saved BA(1500,5) edges to datasets/ktruss_edges.txt
PS C:\Users\Lenovo\Desktop\AAD_pj-main\datasets> cd ..
PS C:\Users\Lenovo\Desktop\AAD_pj-main> ./social_network hits_ablation datasets/ktruss_edges.txt
Γ£ô Graph loaded from datasets/ktruss_edges.txt
  Nodes: 1500, Edges: 7485

=======================================================
  HITS ABLATION & PERFORMANCE STUDY
  Dataset: ktruss_edges.txt
=======================================================
  Converged in 24 iterations

[Comparison] HITS Hubs vs. Degree Centrality (Top 20)
Rank | HITS Hub ID | Degree ID | Match?
-----|-------------|-----------|-------
   1 |           4 |         4 | Yes
   2 |           2 |         2 | Yes
   3 |           5 |         5 | Yes
   4 |           6 |         6 | Yes
   5 |           0 |         0 | Yes
   6 |          10 |         8 | Yes
   7 |           8 |        10 | Yes
   8 |           1 |        16 | Yes
   9 |           9 |         9 | Yes
  10 |          16 |         1 | Yes
  11 |          14 |        14 | Yes
  12 |          15 |        17 | Yes
  13 |          17 |        15 | Yes
  14 |           3 |         7 | Yes
  15 |           7 |        24 | Yes
  16 |          24 |         3 | Yes
  17 |          35 |        42 | Yes
  18 |          11 |        34 | Yes
  19 |          42 |        35 | Yes
  20 |          12 |        11 | NO

-------------------------------------------------------
METRICS REPORT FOR PROPOSAL:
-------------------------------------------------------
1. Runtime (Complexity):     63 ms
2. Convergence Speed:        (See iteration log above)
3. Ablation Loss Metric:     5% Difference
   (Top-20 Similarity: 95%)
-------------------------------------------------------
INTERPRETATION: High similarity. The graph topology makes Hubs and Authorities
synonymous with popularity (likely random/undirected structure).
=======================================================
PS C:\Users\Lenovo\Desktop\AAD_pj-main> cd ..  
PS C:\Users\Lenovo\Desktop> cd .\AAD_pj-main\
PS C:\Users\Lenovo\Desktop\AAD_pj-main> cd .\datasets\
PS C:\Users\Lenovo\Desktop\AAD_pj-main\datasets> ./a.exe
Γ£ô Generated Barabasi-Albert: 1500 nodes, 7485 edges (m=5)
Saved BA(1500,5) edges to datasets/ktruss_edges.txt
PS C:\Users\Lenovo\Desktop\AAD_pj-main\datasets> cd ..
PS C:\Users\Lenovo\Desktop\AAD_pj-main> ./social_network hits_ablation datasets/ktruss_edges.txt
Γ£ô Graph loaded from datasets/ktruss_edges.txt
  Nodes: 1500, Edges: 7485

=======================================================
  HITS ABLATION & PERFORMANCE STUDY
  Dataset: ktruss_edges.txt
=======================================================
  Converged in 22 iterations

[Comparison] HITS Hubs vs. Degree Centrality (Top 20)
Rank | HITS Hub ID | Degree ID | Match?
-----|-------------|-----------|-------
   1 |           9 |         9 | Yes
   2 |           7 |         7 | Yes
   3 |           0 |         0 | Yes
   4 |           3 |         3 | Yes
   5 |           6 |         2 | Yes
   6 |           2 |         6 | Yes
   7 |           5 |         4 | Yes
   8 |           4 |         5 | Yes
   9 |          12 |        10 | Yes
  10 |           1 |        12 | Yes
  11 |          10 |        17 | Yes
  12 |          13 |        30 | Yes
  13 |          17 |        35 | Yes
  14 |          15 |        13 | Yes
  15 |          30 |        15 | Yes
  16 |          35 |         8 | Yes
  17 |          21 |        21 | Yes
  18 |           8 |         1 | Yes
  19 |          18 |        20 | NO
  20 |          25 |        39 | NO

-------------------------------------------------------
METRICS REPORT FOR PROPOSAL:
-------------------------------------------------------
1. Runtime (Complexity):     47 ms
2. Convergence Speed:        (See iteration log above)
3. Ablation Loss Metric:     10% Difference
   (Top-20 Similarity: 90%)
-------------------------------------------------------
INTERPRETATION: High similarity. The graph topology makes Hubs and Authorities
synonymous with popularity (likely random/undirected structure).
=======================================================
PS C:\Users\Lenovo\Desktop\AAD_pj-main>