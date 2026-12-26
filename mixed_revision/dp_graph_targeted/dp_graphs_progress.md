# DP & Graphs — Problem Progress Tracker

## Overall summary

- **Problems covered:** 11
- **DP:** 2
- **Graphs:** 9
- **Strongest areas:** DSU fundamentals, basic topological sorting, constrained shortest paths.
- **Areas needing reinforcement:** Tarjan's low-link reasoning, incremental connectivity, bipartite graph modelling, complexity analysis.
- **Current difficulty:** L4 exposure; continue strengthening independent SDE2-level derivation before increasing difficulty.

## Progress table

| Date | Topic | Problem | Difficulty | Recognition | Derivation | Implementation | Independence | Notes / Gap |
|---|---|---|---|---|---|---|---|---|
| 2026-12-12 | DP - Weighted Interval Scheduling | LC 2054 - Two Best Non-Overlapping Events | L2 | Green | Yellow | Yellow | Guided | Derived pick/skip DP and binary-search transition. Needed correction to tuple comparator and memoization. |
| 2026-12-12 | DP - Subset Sum / 0-1 Knapsack | LC 416 - Partition Equal Subset Sum | L2 | Green | Green | Green | Yellow | Implemented brute force, memoization, tabulation and 1D DP. Corrected descending iteration for 0/1 selection. Complexity analysis needs reinforcement. |
| 2026-12-12 | Graphs - Constrained Shortest Path | LC 787 - Cheapest Flights Within K Stops | L2 | Green | Green | Green | Yellow | Derived expanded state `(node, flights_remaining)` and layered relaxation. Needed guided dry-run for the two-array approach. |
| 2026-12-13 | Graphs - 0-1 Shortest Path | LC 1368 - Minimum Cost to Make at Least One Valid Path in a Grid | L3 | Green | Green | Green | Yellow | Recognized 0-1 BFS after prompting. Correctly implemented deque relaxation. Independent pattern recognition needs verification. |
| 2026-12-13 | Graphs - Topological Sort / Cycle Detection | LC 207 - Course Schedule | L2 | Green | Green | Green | Yellow | Independently modelled prerequisites and implemented Kahn's algorithm. Correct cycle detection. |
| 2026-12-14 | Graphs - DSU / Cycle Detection | LC 684 - Redundant Connection | L2 | Green | Green | Green | Green | Independently derived DSU cycle detection and last-violation tracking. Implemented path compression and union by size. |
| 2026-12-16 | Graphs - DSU / Accounts & Identity | LC 721 - Accounts Merge | L2 | Green | Green | Yellow | Green | Independently derived email-to-account mapping and DSU merges. Missed required lexicographic sorting. |
| 2026-12-16 | Graphs - DSU / Dynamic Connectivity | LC 305 - Number of Islands II | L3 | Yellow | Yellow | Green | Yellow | Needed guidance to derive incremental component counting. Corrected duplicate handling and successful-union bookkeeping. |
| 2026-12-16 | Graphs - DSU / Bipartite Graph Modelling | LC 947 - Most Stones Removed with Same Row or Column | L3 | Yellow | Red | Green | Yellow | Needed guided derivation of row-column bipartite transformation. Completed coordinate-compressed DSU implementation. |
| 2026-12-17 | Graphs - Bridges / Tarjan Low-Link | LC 1192 - Critical Connections in a Network | L4 | Yellow | Yellow | Green | Yellow | Needed guided understanding of `disc[]`, `low[]`, and bridge condition. Subsequently implemented Tarjan DFS correctly, including disconnected components. |
| 2026-12-17 | Graphs - Articulation Points / Tarjan Low-Link | Articulation Points | L4 | Yellow | Yellow | Green | Yellow | Understood root/non-root conditions after consulting an external explanation. Correctly reasoned about independent child subtrees afterward. Needs cold derivation. |
| 2026-12-17 | DP - Subsequences / Alternating Sum | LC 1911 - Maximum Alternating Subsequence Sum | L2 | Green | Green | Green | Yellow | Initially carried accumulated sum unnecessarily. Reduced state to (index, next sign). Implemented memoization, tabulation and space optimization. |
| 2026-12-17 | DP - Pick/Skip / Non-Adjacent Selection | LC 198 - House Robber | L2 | Green | Green | Green | Green | Independently derived brute force, memoization and tabulation. Corrected rolling-state update order: prev2 = prev1 before prev1 = curr. |
| 2026-12-17 | DP - Circular Pick/Skip | LC 213 - House Robber II | L2 | Green | Green | Green | Green | Independently derived two-case decomposition: exclude first or exclude last. Reused rolling-state linear DP correctly. O(n) time, O(1) auxiliary space. |
| 2026-12-17 | Graphs - Connected Components / BFS | Connected Components in an Undirected Graph | L2 | Green | Green | Green | Green | Independently implemented BFS across disconnected components. Correct visited invariant and component counting. O(V+E) time, O(V+E) auxiliary space. |
| 2026-12-17 | Graphs - Bipartite Graph / Two-Colouring | Is Graph Bipartite | L3 | Green | Green | Green | Yellow | Independently derived DFS two-colouring. Initially passed visited array by value; corrected to reference after review. Understands odd-cycle equivalence. |
| 2026-12-17 | Graphs - Connected Components / Adjacency Matrix | LC 547 - Number of Provinces | L2 | Green | Green | Green | Yellow | Implemented DFS directly on adjacency matrix. Avoided unnecessary adjacency-list conversion. O(V²) time, O(V) auxiliary space. |
| 2026-12-18 | DP - LIS / Binary Search Optimization | LC 300 - Longest Increasing Subsequence (O(n log n)) | L3 | Green | Yellow | Green | Yellow | Implemented tails with lower_bound correctly. Understands replacement and extension operations. Needs independent derivation of the tails invariant. |
| 2026-12-21 | DP - Subsequences / Counting | LC 115 - Distinct Subsequences | L4 | Green | Yellow | Green | Yellow | Initially introduced an invalid target-skip branch. Corrected the recurrence to match or skip source characters. Independently implemented memoization, tabulation and 1D compression using a rolling diagonal. |
| 2026-12-21 | DP - Interval DP / Last Operation | LC 312 - Burst Balloons | L4 | Green | Green | Green | Green | Independently derived the last-balloon formulation, fixed boundary neighbours, and interval decomposition. Implemented memoization and tabulation with correct traversal order. Complexity analysis needs explicit recall. |
| 2026-12-24 | Graphs - Bridges / Tarjan Low-Link | Find All Bridges (LC 1192 variant) | L4 | Green | Yellow | Green | Yellow | Warm reimplementation of Tarjan DFS. Correctly implemented discovery and low-link updates, bridge condition, disconnected components, and analysed O(V+E) complexity. Cold recall still pending. |
| 2026-12-25 | Graphs - Articulation Points / Tarjan Low-Link | Articulation Points | L4 | Green | Green | Green | Yellow | Corrected and explained the non-root condition low[child] >= disc[node], distinguished it from the bridge condition, and implemented the complete algorithm. Warm revisit; cold recall pending. |

## Patterns covered

### Dynamic Programming
- Weighted interval scheduling
- Pick/skip DP
- Binary-search transition inside DP
- Subset sum
- 0/1 Knapsack
- Memoization, tabulation and space optimization

### Graphs
- Constrained shortest paths
- Expanded-state graphs
- Layered relaxation
- 0-1 BFS
- Topological sorting and cycle detection
- DSU with path compression and union by size
- Incremental connectivity
- Bipartite graph modelling
- Bridges using Tarjan's algorithm
- Articulation points using low-link values

## Priority gaps for future sessions

1. **Tarjan's algorithm:** Cold derivation of `disc[]`, `low[]`, bridges and articulation points. Understand why the conditions differ (`>` versus `>=`).
2. **DSU:** Revisit dynamic connectivity and bipartite transformations without guidance.
3. **Complexity analysis:** Be precise about vertices, edges, unique entities, sorting and auxiliary space.
4. **DP:** Continue mixed practice to retain state and transition derivation.
5. **Independent recognition:** Revisit problems without seeing their topic labels or intended algorithms.

## Current learning status

- Green implementation does not automatically mean independent derivation.
- Guided learning and independent problem-solving are tracked separately.
- Tarjan's algorithm is currently learned through guided explanation, not yet independently mastered.
- Prioritize breadth and retention over immediately increasing difficulty.