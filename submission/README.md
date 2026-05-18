# Hackathon Squad Solution: Super-Solver for MWIS

This project implements an advanced meta-heuristic algorithm to solve the **Maximum Weight Independent Set (MWIS)** problem, specifically tailored for selecting a hackathon squad with conflicting pairs.

## Algorithm Overview
The "Super-Solver" combines several state-of-the-art combinatorial optimization techniques:

1.  **Component Decomposition:** The conflict graph is decomposed into connected components. Each component is solved independently (Divide and Conquer), which significantly improves performance on sparse graphs.
2.  **GRASP (Greedy Randomized Adaptive Search Procedure):** An initial solution is constructed using a randomized greedy heuristic based on a custom score ($Skill / (Degree + 1)$).
3.  **Iterated Local Search (ILS):** The solver iteratively explores neighborhoods by applying perturbations and local refinement.
4.  **Local Refinement:** A multi-neighborhood search that performs 1-for-1, 1-for-2, and 2-for-1 swaps to improve the total skill rating.
5.  **Destroy-and-Repair (LNS):** To escape local optima, the solver randomly "destroys" parts of the current best team (5-10% of nodes) and "repairs" it using greedy reconstruction.
6.  **Time-Aware Execution:** The solver monitors its execution time and continues to refine the solution until the 5-minute limit is approached.

## Performance
- **Time Complexity:** $O(N \log N + M + K \cdot (\text{Local Search}))$, where $K$ is the number of iterations.
- **Space Complexity:** $O(N + M)$ to store the adjacency list and metadata.
- **Efficiency:** Handles $N=200,000$ and large $M$ within seconds while delivering high-quality solutions.

## How to Run
### Prerequisites
- A C++ compiler supporting C++20 (e.g., `g++`)

### Compilation
```bash
g++ -O3 -std=c++20 solution.cpp -o solution
```

### Execution
```bash
./solution < input.txt > output.txt
```

## Input Format
- First line: `N` (number of coders) and `M` (number of conflicts)
- Second line: `N` skill ratings (integers)
- Next `M` lines: Conflict pairs `u v` (1-indexed)

## Output Format
- First line: Total skill rating of the selected squad
- Second line: Space-separated, sorted indices of selected coders
