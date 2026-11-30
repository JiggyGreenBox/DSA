
# DSA Topic Coverage & Readiness

Last updated: YYYY-MM-DD

## Readiness definitions

| Status | Criteria |
|---|---|
| Untested | No meaningful recent evidence |
| Exposure | Patterns encountered, independent ability unverified |
| Developing | Some independent success, but inconsistent |
| SDE2-ready | Representative Mediums solved independently, variations handled, implementation reliable |
| SDE3-stretch | Hard problems and difficult variations independently derived, with strong follow-up handling |

SDE3-stretch is an additional level, not a prerequisite for SDE2 readiness.

## Topic readiness

| Topic | SDE2 readiness | SDE3 readiness | Last practised | Main gap / next action |
|---|---|---|---|---|
| Arrays | | | | |
| Binary Search | | | | |
| Hashing | | | | |
| Prefix Sum — Earliest Index for Longest Subarray | Developing | Untested | Nov 27 | Exact `prefix - K` lookup, earliest-index preservation, unconditional prefix insertion; cold reattempt |
| Sliding Window — At Most K Distinct | Developing | Untested | Nov 27 | Correct independent implementation; broaden subpattern coverage and introduce harder variations |
| Linked Lists | | | | |
| Stack / Queue | | | | |
| Heaps | | | | |
| Greedy | | | | |
| Binary Trees — Maximum Path Sum | Developing | Untested | Nov 27 | Negative subtree contributions and all-negative trees; cold reattempt LC124 |
| BST | | | | |
| Graphs | | | | |
| Dynamic Programming | | | | |
| Recursion / Backtracking | | | | |
| Bitwise / XOR | | | | |
| Tries | | | | |
| Sorting | | | | |
| Advanced Strings | | | | |

## Subtopic gaps

Track only meaningful gaps, not every problem.

| Topic / Subtopic | Gap | Evidence | Next action |
|---|---|---|---|
| Prefix Sum + HashMap | Implementation | LC560 / Sum K | Cold reattempt |
| Binary Tree Path | Negative contributions | LC124 | Cold reattempt |
| DP | State / transition derivation | LC152 | Targeted practice |
| Linked List | Cycle entry reasoning | LC287 | Re-derive independently |

## Coverage observations

## Latest observations — Nov 27

- Strong pattern recognition across all three problems.
- Binary Tree Maximum Path Sum: correct conceptual derivation, but implementation needs reinforcement around negative contributions.
- Longest Subarray Sum K: correct prefix-sum recognition, but implementation errors in lookup, insertion and earliest-index handling.
- At Most Two Distinct: independent correct sliding-window derivation and implementation.
- Numeric bounds: reviewed int vs long long; reinforce estimating maximum intermediate values before coding.

## Current priorities

- Prefix Sum: repair exact lookup and earliest-index invariant.
- Binary Trees: reinforce maximum path contribution and all-negative cases.
- Sliding Window: ready for more difficult variations, but broader coverage is still needed.
