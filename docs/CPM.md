Two files have been made to generate random graphs with the two given methods. ER.cpp and BA.cpp are acronyms for the two given methods. 

For clique analysis we used ER.cpp and for K-truss we used BA.cpp. 

To run ER.cpp:

g++ ER.cpp ../src/core.Graph.cpp

This creates a file edges.txt which has an undirected graph that fits parameters set in ER.cpp.

To run BA.cpp

g++ BA.cpp ../src/core/Graph.cpp 

This creates a file ktruss_edges.txt which has an undirected graph that fits parameters set in ER.cpp.

n - number of nodes  - would remain constant throughout experimenting (35 nodes)
k - size of clusers  - we will see what size of k suits best
p - edge probility  - to make denser and sparser graphs

dead nodes- not part of any clique

with a higher k value, you'd need more edges per clique

[the no. of edges is dependent on the probability value]


hypothesis - density of the graph is the main dependant factor when considering the k value.

so comparing dense and sparser graphs,
for denser graph, a higher k value would be better, cause that would mean that any edge in the clique adjacency graph would be a stonger connection (it is better if two stranger have more friends in common than lesser for recommending them to each other)

for sparser grapghs a high k value would just result in more dead nodes, so since there are already few edges, a low k value would be better.

NOTE - at k = 2, either they will all be one large community, or there would be a few dead note, that were dead to begin with

now testing sparer graphs which is made by taking two values of low edge probalitities, p = 0.1, 0.3

When p = 0.1 (64 edges), Density: 0.102521
at k = 3, mix of dead nodes, but we can see more communities.
at k >= 4 all dead nodes, as it is spare graph with lesser chance of a node having a clique of size 4.

When p = 0.3 (165 edges), Density: 0.295798
at k = 3 with more edges, even at p = 3, the entire graph is one community.
at k = 4 multiple communities formed.
at k = 5 fewer communities, more dead nodes
at k >= 6 all dead nodes.

now testing denser graphs which is made by taking two values of higher edge probabilities, p = 0.5, 0.7

When p = 0.5 (300 edges), Density: 0.50084
at k <= 5 all nodes are connected together by one community.
at k = 6 tons of communities
at k >= 7 all dead communities

when p = 0.7 (425 edges) Density: 0.702521
at k <= 8 all just one big community
at k = 9 more communities form
at k = 10 more dead node, fewer communities (not many that can be of that size)
at k >= 11 all dead communities


Therefore, we see that, with higher density, we need a higher k value to even see the various communities. 
And this help form better friendship recommendations between two people.


now testing for a different n value, 
both when lower and higher, the results remained fixed based on the density of the graph.

i.e when nodes = 35, p = 0.7, and density = 0.702521, the results remain similar to when nodes = 20, p = 0.7 and density = 0.727941, even if number of edges are differnet. 


no. of node don't matter, it is purely density based.


PS C:\Users\Lenovo\Desktop\AAD_pj-main> ./social_network cpm_study datasets/karate.txt                                      
Γ£ô Graph loaded from datasets/karate.txt                                                                                   
  Nodes: 34, Edges: 78                                                                                                      

=== GRAPH STATISTICS ===
Type: Undirected
Nodes: 34
Edges: 78
Average Degree: 4.58824
Max Degree: 17
Min Degree: 1
Density: 0.139037

==========================================================
 1. PARAMETER SENSITIVITY (CPM k=3,4,5)
==========================================================
K | Overlaps (Bridges) | Avg Density | Runtime (ms)
--|--------------------|-------------|-------------
Γ£ô Found 45 cliques of size 3
Γ£ô Found 3 overlapping communities
Γ£ô Wedged DOT created: results/visualisations/cpm_study_karate.txt_k3.dot
3 | 2                  | 0.622       | 0.000
Γ£ô Found 11 cliques of size 4
Γ£ô Found 3 overlapping communities
Γ£ô Wedged DOT created: results/visualisations/cpm_study_karate.txt_k4.dot
4 | 2                  | 0.978       | 0.000
Γ£ô Found 2 cliques of size 5
Γ£ô Found 1 overlapping communities
Γ£ô Wedged DOT created: results/visualisations/cpm_study_karate.txt_k5.dot
5 | 0                  | 0.933       | 0.000

==========================================================
 2. ABLATION BASELINE: Label Propagation (LPA)
==========================================================
  Converged in 11 iterations
Γ£ô Community DOT created: results/visualisations/cpm_study_LPA_baseline_karate.txt.dot
LPA Runtime      : 0.000 ms
LPA Overlaps     : 0 (Hard Partitioning)
Visual Comparison:
  [CPM] results/visualizations/cpm_study_karate.txt_k3.dot (Shows Overlaps)
  [LPA] results/visualisations/cpm_study_LPA_baseline_karate.txt.dot (Shows Loss of Bridges)
PS C:\Users\Lenovo\Desktop\AAD_pj-main> ./social_network cpm_study datasets/lesmis_numeric.txt
Γ£ô Graph loaded from datasets/lesmis_numeric.txt
  Nodes: 77, Edges: 254

=== GRAPH STATISTICS ===
Type: Undirected
Nodes: 77
Edges: 254
Average Degree: 6.5974
Max Degree: 36
Min Degree: 1
Density: 0.0868079

==========================================================
 1. PARAMETER SENSITIVITY (CPM k=3,4,5)
==========================================================
K | Overlaps (Bridges) | Avg Density | Runtime (ms)
--|--------------------|-------------|-------------
Γ£ô Found 467 cliques of size 3
Γ£ô Found 4 overlapping communities
Γ£ô Wedged DOT created: results/visualisations/cpm_study_lesmis_numeric.txt_k3.dot
3 | 4                  | 0.797       | 3.000
Γ£ô Found 639 cliques of size 4
Γ£ô Found 4 overlapping communities
Γ£ô Wedged DOT created: results/visualisations/cpm_study_lesmis_numeric.txt_k4.dot
4 | 3                  | 0.825       | 7.000
Γ£ô Found 644 cliques of size 5
Γ£ô Found 5 overlapping communities
Γ£ô Wedged DOT created: results/visualisations/cpm_study_lesmis_numeric.txt_k5.dot
5 | 5                  | 0.886       | 10.000

==========================================================
 2. ABLATION BASELINE: Label Propagation (LPA)
==========================================================
  Converged in 20 iterations
Γ£ô Community DOT created: results/visualisations/cpm_study_LPA_baseline_lesmis_numeric.txt.dot
LPA Runtime      : 1.000 ms
LPA Overlaps     : 0 (Hard Partitioning)
Visual Comparison:
  [CPM] results/visualizations/cpm_study_lesmis_numeric.txt_k3.dot (Shows Overlaps)
  [LPA] results/visualisations/cpm_study_LPA_baseline_lesmis_numeric.txt.dot (Shows Loss of Bridges)
PS C:\Users\Lenovo\Desktop\AAD_pj-main> ./social_network cpm_study datasets/dolphins_numeric.txt
Γ£ô Graph loaded from datasets/dolphins_numeric.txt
  Nodes: 62, Edges: 159

=== GRAPH STATISTICS ===
Type: Undirected
Nodes: 62
Edges: 159
Average Degree: 5.12903
Max Degree: 12
Min Degree: 1
Density: 0.0840825

==========================================================
 1. PARAMETER SENSITIVITY (CPM k=3,4,5)
==========================================================
K | Overlaps (Bridges) | Avg Density | Runtime (ms)
--|--------------------|-------------|-------------
Γ£ô Found 95 cliques of size 3
Γ£ô Found 4 overlapping communities
Γ£ô Wedged DOT created: results/visualisations/cpm_study_dolphins_numeric.txt_k3.dot
3 | 6                  | 0.475       | 0.000
Γ£ô Found 27 cliques of size 4
Γ£ô Found 4 overlapping communities
Γ£ô Wedged DOT created: results/visualisations/cpm_study_dolphins_numeric.txt_k4.dot
4 | 0                  | 0.784       | 0.000
Γ£ô Found 3 cliques of size 5
Γ£ô Found 2 overlapping communities
Γ£ô Wedged DOT created: results/visualisations/cpm_study_dolphins_numeric.txt_k5.dot
5 | 0                  | 0.967       | 0.000

==========================================================
 2. ABLATION BASELINE: Label Propagation (LPA)
==========================================================
  Converged in 15 iterations
Γ£ô Community DOT created: results/visualisations/cpm_study_LPA_baseline_dolphins_numeric.txt.dot
LPA Runtime      : 1.000 ms
LPA Overlaps     : 0 (Hard Partitioning)
Visual Comparison:
  [CPM] results/visualizations/cpm_study_dolphins_numeric.txt_k3.dot (Shows Overlaps)
  [LPA] results/visualisations/cpm_study_LPA_baseline_dolphins_numeric.txt.dot (Shows Loss of Bridges)
PS C:\Users\Lenovo\Desktop\AAD_pj-main> ./social_network cpm_study datasets/facebook.txt
Γ£ô Graph loaded from datasets/facebook.txt
  Nodes: 4039, Edges: 88234

=== GRAPH STATISTICS ===
Type: Undirected
Nodes: 4039
Edges: 88234
Average Degree: 43.691
Max Degree: 1045
Min Degree: 1
Density: 0.01082

==========================================================
 1. PARAMETER SENSITIVITY (CPM k=3,4,5)
==========================================================
K | Overlaps (Bridges) | Avg Density | Runtime (ms)
--|--------------------|-------------|-------------
Γ£ô Found 1612010 cliques of size 3
PS C:\Users\Lenovo\Desktop\AAD_pj-main>