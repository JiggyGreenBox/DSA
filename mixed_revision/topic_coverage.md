# DSA Topic Coverage

Last updated: 2026-11-30

## 1. Topic-level coverage

Coverage:
- Untested: No recent evidence
- Limited: One or two subpatterns tested
- Partial: Several subpatterns tested, important gaps remain
- Broad: Representative subpatterns tested across multiple difficulty levels

| Topic | Coverage | Medium evidence | Hard evidence | SDE2 readiness | SDE3 readiness | Next priority |
|---|---|---:|---:|---|---|---|
| Arrays | Broad | Multiple | Some | Developing | Developing | Advanced variations |
| Binary Search | Partial | Some | Limited | Developing | Untested | Search families |
| Hashing | Partial | Some | Limited | Developing | Untested | Collision / frequency variations |
| Prefix Sum | Partial | Multiple | Limited | Developing | Untested | Pause; revisit only if needed |
| Sliding Window | Limited | One | None | Developing | Untested | Variable-window variations |
| Two Pointers | Partial | Some | Limited | Developing | Untested | Uncovered patterns |
| Linked Lists | Limited | One | None | Developing | Untested | Reversal, merging, cycles |
| Stack / Queue | Partial | Some | Limited | Developing | Untested | Monotonic stack / queue |
| Heaps | Limited | One | None | Developing | Untested | Top-K, scheduling, k-way merge |
| Greedy | Partial | Some | Limited | Developing | Untested | Interval and scheduling variations |
| Binary Trees | Limited | One | None | Developing | Untested | Traversals, construction, LCA |
| BST | Untested | None | None | Untested | Untested | Core operations |
| Graphs | Partial | Some | Limited | Developing | Untested | Shortest paths, MST, DSU |
| DP | Limited | Some | Limited | Developing | Untested | Grid, subsequence, stocks |
| Recursion / Backtracking | Partial | Some | Limited | Developing | Untested | Pruning and advanced variations |
| Bitwise / XOR | Limited | One | None | Developing | Untested | Bit manipulation patterns |
| Tries | Untested | None | None | Untested | Untested | Basic and advanced trie |
| Sorting | Untested | None | None | Untested | Untested | Sorting patterns |
| Advanced Strings | Untested | None | None | Untested | Untested | KMP, Z, Rabin-Karp |

Note: Initial readiness values are provisional and should be recalibrated using actual independent attempts. Previous study alone is not sufficient evidence of current readiness.

## 2. Subtopic coverage

| Topic | Subtopic | Evidence / Problems | Difficulty tested | Coverage | Next action |
|---|---|---|---|---|---|
| Linked Lists | Reordering | LC 143 | Medium | Limited | Test another pattern |
| Linked Lists | Cycle detection / entry | LC 287 | Medium | Limited | Revisit derivation |
| Prefix Sum | Longest subarray sum K | Cold reattempt | Medium | Tested | No immediate repetition |
| Prefix XOR | Subarray XOR K | Count Subarrays With Given XOR K | Hard | Limited | Test another XOR family |
| Sliding Window | At most K distinct | At Most Two Distinct | Medium | Limited | Harder variation |
| Binary Trees | Maximum path sum | LC 124 | Hard | Limited | Cold reattempt pending |

Add rows as new subpatterns are encountered.

## 3. Difficulty coverage

| Topic | Medium attempts | Hard attempts | Independent Medium solves | Independent Hard solves | Evidence gap |
|---|---:|---:|---:|---:|---|
| Arrays | | | | | |
| Linked Lists | | | | | |
| Trees | | | | | |
| Graphs | | | | | |
| DP | | | | | |
| Other topics | | | | | |

## 4. Coverage audit

Review every 10 days.

Questions:
- Which topics received no attempts?
- Which topics have only one narrow subpattern tested?
- Which topics have Medium evidence but no Hard evidence?
- Which topics have Hard exposure but unreliable implementation?
- Which topics are ready for more difficult variations?
- Which topics have repeated problems without expanding coverage?

## 5. Current rotation priorities

1. Linked Lists
2. Binary Trees and BST
3. Graphs
4. DP
5. Sliding Window / Two Pointers
6. Heaps and Sorting
7. Tries and Advanced Strings
8. Bitwise / XOR

Prefix Sum is temporarily deprioritized unless a specific weakness appears.