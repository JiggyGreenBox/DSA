# Current Revision Priorities
Updated: 2026-12-02

## Next Session
1. Start with Burst Balloons (LC 312, Hard).
   - Not attempted yet.
   - Derive the interval DP state and transition.
   - Focus on why choosing the last balloon in an interval is useful.
   - Attempt independently before receiving hints.

## Pending Follow-ups

### High priority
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

### Existing follow-ups
- LC 124 — Binary Tree Maximum Path Sum: cold reattempt.
- LC 76 — Minimum Window Substring: independent implementation, including returning the actual substring.
- Prefix sum — retain the implementation follow-up from the Longest Subarray Sum K attempts, but do not schedule routine prefix-sum repetition unless needed.

## Topic Rotation
Prioritize breadth across:
1. Linked Lists
2. Binary Trees / BST
3. Graphs
4. Dynamic Programming
5. Sliding Window / Two Pointers
6. Heaps / Sorting
7. Tries / Advanced Strings
8. Bitwise / XOR

Prefix Sum remains temporarily paused.

## Scheduling Rules
- Daily core: 2 Medium breadth problems from different topics + 1 Hard/stretch problem from another topic.
- On 6-problem days: add 1 Medium, 1 Hard/stretch and 1 adaptive problem.
- Use adaptive slots for repairs only when evidence justifies them; otherwise prioritize breadth.
- Reassess coverage and rotation every 10 days.
- A guided correction does not count as independent mastery. Use cold reattempts before upgrading readiness.