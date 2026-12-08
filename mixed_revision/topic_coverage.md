# DSA Topic Coverage

Last updated: 2026-12-05

## 1. Topic-level coverage

Coverage:
- Untested: No recent independent problem-solving evidence
- Limited: One or two subpatterns tested
- Partial: Several subpatterns tested, important gaps remain
- Broad: Representative subpatterns tested across multiple difficulty levels

| Topic | Coverage | Medium evidence | Hard evidence | SDE2 readiness | SDE3 readiness | Next priority |
|---|---|---|---|---|---|---|
| Arrays | Broad | Multiple | Some | Developing | Developing | Advanced variations |
| Binary Search | Partial | Some | Limited | Developing | Untested | Search families |
| Hashing | Partial | Multiple | Limited | Developing | Untested | Frequency variations |
| Prefix Sum | Partial | Multiple | Limited | Developing | Untested | Paused; revisit if needed |
| Sliding Window | Partial | Multiple | One attempted | Developing | Untested | LC 76 cold implementation; harder variations |
| Two Pointers | Partial | Some | Limited | Developing | Untested | Uncovered patterns |
| Linked Lists | Limited | Multiple | None | Developing | Untested | Pointer rearrangement, reversal, merging, cycles |
| Stack / Queue | Partial | Some | Multiple | Developing | Untested | Monotonic stack / queue |
| Heaps | Limited | One | None | Developing | Untested | Scheduling, k-way merge |
| Greedy | Partial | Some | Limited | Developing | Untested | Interval and scheduling variations |
| Binary Trees | Partial | Multiple | One | Developing | Untested | Construction, LCA; LC 124 cold reattempt |
| BST | Limited | One | None | Developing | Untested | Core operations and validation |
| Graphs | Partial | Multiple | Hard attempts | Developing | Untested | Shortest paths, DFS cycle detection, MST, DSU |
| DP | Partial | Multiple | Limited | Developing | Untested | Interval DP, grid, subsequence, stocks |
| Recursion / Backtracking | Partial | Some | Limited | Developing | Untested | Pruning and advanced variations |
| Bitwise / XOR | Limited | One | One | Developing | Untested | Bit manipulation patterns |
| Tries | Untested | None | None | Untested | Untested | Basic and advanced trie |
| Sorting | Untested | None | None | Untested | Untested | Sorting patterns; bucket sort implementation |
| Advanced Strings | Untested | None | None | Untested | Untested | KMP, Z, Rabin-Karp |
| Data Structure Design | Untested | None | None | Untested | Untested | Vector + hashmap combinations, index bookkeeping, swap-and-pop, LRU Cache |

Notes:
- Readiness is provisional. Coverage does not automatically establish SDE2 or SDE3 readiness.
- Distinguish independent solves, corrected implementations and guided learning.
- Official difficulty and observed challenge are separate.
- Conceptual learning does not count as independent implementation evidence.
- LC 240 provides independent evidence for sorted matrix elimination, but does not establish broad matrix-problem coverage.
- LC 312 exposed an interval DP gap; it is a learning priority, not independent Hard evidence.
- LC 380 exposed an unfamiliar data-structure design category. Its guided solution does not count as independent implementation evidence.
- LC 328 provides guided evidence for odd/even pointer rearrangement, not independent mastery.

## 2. Subtopic coverage and pending evidence

| Topic | Subtopic | Evidence / Problems |