
# DP + Graphs Progress

## Summary

- Problems attempted: 4
- DP: 2
- Graphs: 2
- Independent mastery: Not yet established for any of the four patterns.
- Strongest evidence: Expanded-state graph modelling and implementation.
- Needs reinforcement: Algorithm selection, independent derivation, complexity analysis.

## Problem Log

| Date | Topic | Problem | Difficulty | Recognition | Derivation | Implementation | Independence | Notes / Gap |
|---|---|---|---|---|---|---|---|---|
| 2026-12-12 | DP - Weighted Interval Scheduling | LC 2054 - Two Best Non-Overlapping Events | L2 | Green | Yellow | Yellow | Yellow | Derived pick/skip DP and binary-search transition with guidance. Needed corrections to tuple comparator and memoization. |
| 2026-12-12 | DP - Subset Sum / 0-1 Knapsack | LC 416 - Partition Equal Subset Sum | L2 | Green | Green | Green | Yellow | Implemented brute force, memoization, tabulation and 1D DP after corrections. Complexity analysis needs reinforcement. |
| 2026-12-12 | Graphs - Constrained Shortest Path | LC 787 - Cheapest Flights Within K Stops | L2 | Green | Green | Green | Yellow | Implemented expanded-state priority queue and layered relaxation. Understood why separate arrays enforce flight limits. |
| 2026-12-13 | Graphs - 0-1 Shortest Path | LC 1368 - Minimum Cost to Make at Least One Valid Path in a Grid | L3 | Green | Green | Green | Yellow | Recognized 0-1 BFS after prompting. Correctly implemented deque relaxation and understood its ordering invariant. |
| 2026-12-13 | Graphs - Topological Sort / Cycle Detection | LC 207 - Course Schedule | L2 | Green | Green | Green | Yellow | Independently derived and implemented Kahn's algorithm. Correct cycle detection. Queue space is O(V), not O(V+E); overall auxiliary space O(V+E). |

## Next Areas

1. Graph cycle detection / topological sorting
2. DSU
3. Bridges and articulation points
4. Interval DP
5. String DP
6. Tree DP
7. Bitmask DP
