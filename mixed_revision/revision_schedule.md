# Current Revision Priorities
Updated: 2026-12-05

## Next Session

1. Start with a Medium Linked List problem from a different pointer-manipulation pattern.
   - Maintain cold-solving practice.
   - Focus on pointer invariants, reference preservation and loop termination.
   - LC 328 (Odd Even Linked List) remains a cold reattempt, but not immediately.

2. Include a problem from an undercovered topic.
   - Prioritize Tries, Sorting, Heaps or Advanced Strings.
   - Avoid repeatedly selecting already well-covered patterns.

3. Continue mixed revision with a Hard/stretch problem.
   - Prefer a familiar pattern that tests independent derivation.
   - Hard problems from unfamiliar patterns should be treated as learning opportunities, not mastery tests.

## Pending Follow-ups

### High priority — existing problems

- LC 1293 — Shortest Path in a Grid with Obstacles Elimination
  - Reimplement the 3D BFS state independently.
  - Ensure the visited check uses the updated remaining eliminations.
  - Explain the state-space complexity.

- LC 98 — Validate Binary Search Tree
  - Rewrite with strict lower/upper bounds.
  - Handle INT_MIN, INT_MAX and an empty tree correctly.

- LC 300 — Longest Increasing Subsequence
  - Fix the O(n²) implementation's answer update.
  - Reconstruct an LIS using predecessor indices in the O(n log n) approach.

- LC 124 — Binary Tree Maximum Path Sum
  - Cold reattempt.

- LC 76 — Minimum Window Substring
  - Independent implementation, including returning the actual substring.

- LC 152 — Maximum Product Subarray
  - Re-derive the maximum/minimum product state.
  - Independently implement and handle negative numbers and zero.

- LC 287 — Find the Duplicate Number
  - Re-derive the Floyd cycle detection approach.
  - Understand why resetting one pointer to the beginning finds the duplicate.

### New learning areas

- LC 312 — Burst Balloons (Hard)
  - Learn interval DP fundamentals.
  - Understand why choosing the last operation makes independent subintervals possible.
  - Derive state boundaries, transitions, base cases and iteration order.
  - Cold reattempt only after learning and related practice.

- LC 328 — Odd Even Linked List (Medium)
  - Revisit odd/even chain invariants.
  - Practice pointer rewiring and termination conditions.
  - Cold