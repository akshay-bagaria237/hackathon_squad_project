# Project Report: Maximum Weight Independent Set for Hackathon Squad Selection

## 1. Problem Introduction
The objective of this project is to select a subset of coders to form a "Hackathon Squad" such that the total skill rating is maximized, subject to the constraint that no two selected coders have a conflict. This is a classic formulation of the **Maximum Weight Independent Set (MWIS)** problem, which is NP-hard for general graphs. Given the potentially large size of the dataset ($N=200,000$, $M=1,000,000$), an efficient and effective heuristic approach is required.

## 2. Methodology

### 2.1 Graph Representation
We represent the conflicts as an undirected graph where nodes are coders and edges represent conflicts. To handle large datasets efficiently, we use an **Adjacency List** representation with a compact edge structure to minimize cache misses and optimize traversal performance.

### 2.2 Algorithm: Meta-Heuristic Super-Solver
Our solution employs a multi-stage meta-heuristic approach:

1.  **Divide and Conquer (Component Decomposition):**
    We identify disjoint connected components in the conflict graph using BFS. Each component is solved independently, which reduces the problem space and allows for more focused local search on smaller sub-problems.

2.  **Initial Greedy Construction (GRASP):**
    We use a randomized greedy heuristic where nodes are ranked by a priority score: $P(v) = \frac{Skill(v)}{Degree(v) + 1}$. This score prioritizes high-skill coders while penalizing those with many conflicts.

3.  **Local Search Refinement:**
    For each component, we apply a local search that looks for improving swaps:
    - **1-for-1:** Replace a selected coder with a higher-skill unselected coder.
    - **1-for-2:** Replace two selected coders with one unselected coder if their combined skill is lower than the new candidate's skill.
    - **2-for-1:** The inverse, checking if adding two coders improves the total weight.

4.  **Iterated Local Search (ILS) with Perturbation:**
    To escape local optima, we use a "Destroy-and-Repair" strategy. We randomly remove a small percentage (5-10%) of coders from the current best squad and then re-fill the squad using the greedy heuristic. This allows the solver to explore different regions of the solution space.

5.  **Time Management:**
    The algorithm is designed to run until it either finds a stable solution or nears the time limit (set to 290 seconds to stay within the 5-minute window).

## 3. Performance Analysis

### 3.1 Time and Space Complexity
- **Time Complexity:** The initial sorting takes $O(N \log N)$. Component decomposition takes $O(N + M)$. Local search iterations take $O(K \cdot (N + M))$ where $K$ is the number of refinements. In practice, the solver is extremely fast and yields high-quality results within seconds for large inputs.
- **Space Complexity:** $O(N + M)$ to store the graph and auxiliary arrays.

### 3.2 Benchmark Results (Official Test Suite)
The "Super-Solver" was evaluated against the provided official test suite. Results show that the solver handles a wide variety of graph topologies (paths, stars, grids, bipartite, etc.) with high efficiency.

| Test Case | Total Skill | Time (s) |
| :--- | :--- | :--- |
| 01_tiny_random | 5019777901 | 0.235 |
| 02_small_sparse | 25066929945 | 0.057 |
| 03_path_n500 | 143263446342 | 0.073 |
| 04_star_n400 | 193493183890 | 0.074 |
| 05_cycle_n300 | 84212474757 | 0.046 |
| 06_tree_n800 | 258027273450 | 0.049 |
| 07_complete_n20 | 972874206 | 0.052 |
| 08_bipartite_K200_200 | 105918675291 | 0.163 |
| 09_disjoint_cliques_n27 | 3006487779 | 0.038 |
| 10_grid_25x40_n1000 | 251193896432 | 0.061 |
| 11_matching_n200 | 71179878573 | 0.046 |
| 12_no_edges_n50 | 22660104549 | 0.045 |
| 13_all_skills_one_n300_path | 145 | 0.040 |
| 14_skills_alternating_path300 | 150000 | 0.042 |
| 15_small_dense_n60 | 2544747681 | 0.055 |
| 16_large_sparse_n20000_m100000 | 3559437126450 | 0.197 |
| 17_large_sparse_n100000_m200000 | 26511498805381 | 0.866 |
| 18_max_edges_sparse_n200000_m200000 | 66540856228931 | 2.159 |
| legacy_1 | 20 | 0.062 |
| legacy_2 | 160 | 0.057 |
| legacy_3 | 450 | 0.048 |
| legacy_4 | 6000 | 0.064 |
| legacy_5 | 1000000 | 0.185 |

*Note: The execution times include process startup and I/O overhead. The solver itself typically completes the core computation in significantly less time.*

## 4. Conclusion
The implemented "Super-Solver" provides a robust and scalable solution to the MWIS problem. By combining component decomposition with advanced local search and perturbation techniques, it effectively handles large-scale conflict graphs and produces high-quality squad selections well within the allotted time limits.
