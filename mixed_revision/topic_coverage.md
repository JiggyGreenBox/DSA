# DSA Topic Coverage

Last updated: 2026-12-02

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
| Linked Lists | Limited | Multiple | None | Developing | Untested | Reversal, merging, cycles |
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

Notes:
- Readiness is provisional. Coverage does not automatically establish SDE2 or SDE3 readiness.
- Distinguish independent solves, corrected implementations and guided learning.
- Official difficulty and observed challenge are separate.
- Conceptual learning does not count as independent implementation evidence.

## 2. Subtopic coverage and pending evidence

| Topic | Subtopic | Evidence / Problems | Difficulty | Status | Next action |
|---|---|---|---|---|---|
| Linked Lists | Reordering | LC 143 | Medium | Limited | Test another pattern |
| Linked Lists | Cycle detection / entry | LC 287 | Medium | Limited | Revisit derivation |
| Prefix Sum | Longest subarray sum K | Cold reattempt | Medium | Implementation needs confirmation | No routine repetition |
| Prefix XOR | Subarray XOR K | Count Subarrays With Given XOR K | Hard | Limited | Test another XOR family |
| Sliding Window | At most K distinct | At Most Two Distinct | Medium | Limited | Harder variation |
| Sliding Window | Minimum Window | LC 76 | Hard | Implementation follow-up | Cold implementation; return actual substring |
| Stack / Queue | Next Greater Element II | LC 503 | Medium | Limited | More monotonic stack variations |
| Stack / Queue | Largest Rectangle | LC 84 | Hard | Partial | Test another monotonic stack problem |
| Heaps | Top K frequent | LC 347 | Medium | Tested | Scheduling or k-way merge |
| Graphs | Topological sorting / Kahn | LC 210 | Medium | Tested | DFS cycle detection |
| Graphs | Grid traversal / BFS | LC 200 | Medium | Tested | DFS, in-place visitation, largest island |
| Graphs | BFS with resource state | LC 1293 | Hard | Implementation follow-up | Independent 3D BFS implementation |
| Binary Trees | Maximum path sum | LC 124 | Hard | Reattempt pending | Cold reattempt |
| Binary Trees | Level-order / right-side view | LC 199 | Medium | Tested | Explore DFS alternative |
| BST | Range validation | LC 98 | Medium | Implementation follow-up | Strict bounds, integer extremes, empty tree |
| DP | Unbounded Knapsack / Coin Change | LC 322 | Medium | Tested | Explore related variations |
| DP | LIS | LC 300 | Medium | Implementation follow-up | Fix O(n²) edge case; implement reconstruction |

Status definitions:
- Untested: Not independently attempted
- Limited: One narrow pattern or incomplete evidence
- Tested: Independent implementation completed
- Partial: Multiple patterns or meaningful variations tested
- Implementation follow-up: Recognition is good, but implementation needs independent confirmation
- Reattempt pending: Previously attempted; cold reattempt still required

### Conceptually learned, not independently implemented

| Topic | Subtopic | Evidence | Next action |
|---|---|---|---|
| Sorting | Bucket / frequency buckets | LC 347 follow-up | Implement from memory |
| Graphs | DFS cycle detection with three states | LC 210 follow-up | Implement independently |
| Graphs | Cycle reconstruction with parent pointers | LC 210 follow-up | Implement independently |

## 3. Difficulty coverage

Update during each 10-day audit. Use actual independent attempts from `table.md`.

| Topic | Medium attempts | Hard attempts | Independent Medium solves | Independent Hard solves | Evidence gap |
|---|---:|---:|---:|---:|---|
| Arrays | | | | | |
| Linked Lists | | | | | |
| Trees / BST | | | | | |
| Graphs | | | | | |
| DP | | | | | |
| Other topics | | | | | |

Do not estimate historical totals without checking the attempt log.

## 4. Ten-day coverage audit

- Which topics received no attempts?
- Which topics have only one narrow subpattern tested?
- Which have Medium evidence but no Hard evidence?
- Which have Hard exposure but unreliable implementation?
- Which patterns were independently solved versus corrected after discussion?
- Which patterns were only explained, without independent implementation?
- Are we repeating problems without expanding coverage?

## 5. Current rotation priorities

1. Binary Trees and BST
2. DP
3. Linked Lists
4. Graphs — shortest paths, cycle detection, MST, DSU
5. Sliding Window / Two Pointers
6. Heaps and Sorting
7. Tries and Advanced Strings
8. Bitwise / XOR

Prefix Sum is temporarily deprioritized unless a specific weakness appears.

Maintain the established 3-problem daily core and the additional 3-problem block on designated days. Include Hard/stretch exposure in each core block.

Do not let repair work routinely displace breadth. Reassess priorities every 10 days using actual independent attempts.