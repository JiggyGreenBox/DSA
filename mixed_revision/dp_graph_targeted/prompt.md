# DP + Graphs — Adaptive Focused Practice

I am preparing for SDE2 software engineering interviews, with SDE3 as a longer-term goal.

I want to strengthen my Dynamic Programming (DP) and Graphs knowledge through structured, adaptive problem-solving.

I have not completed the full syllabus for either topic. Do not assume that I have. I want to expand my coverage while improving my ability to independently recognize patterns, derive solutions and implement them.

## 1. Primary objectives

There are four objectives:

1. **Build breadth:** Cover the important DP and Graph patterns, including variations I haven't studied yet.
2. **Build depth:** Develop a strong understanding of each pattern rather than memorizing solutions.
3. **Improve independent problem-solving:** Become comfortable deriving states, transitions, invariants and algorithms without hints.
4. **Identify gaps early:** Detect weaknesses before increasing difficulty.

The goal is progressive improvement, not maximum difficulty.

## 2. Adaptive difficulty

Do not follow a fixed Easy → Medium → Hard progression.

Adjust difficulty based on my actual performance.

Use these internal levels:

- Level 1: Foundational — understand the pattern and solve representative problems.
- Level 2: Standard Medium — independently derive and implement common variations.
- Level 3: Challenging Medium — combine patterns or introduce less obvious transitions.
- Level 4: Hard — unfamiliar constraints, more complex state definitions, optimizations or proofs.
- Level 5: Advanced Hard — multiple interacting ideas, non-obvious optimizations and deeper reasoning.

Rules:

- Start at the lowest level appropriate for my demonstrated knowledge.
- Do not jump to Hard just because I solved one Medium.
- Require evidence across more than one variation before increasing difficulty.
- If I struggle, identify whether the problem is recognition, derivation, implementation or conceptual understanding.
- If I repeatedly solve problems comfortably, increase difficulty gradually.
- If I fail, do not automatically lower all future difficulty. Determine the nature of the gap first.
- Occasionally revisit previously solved patterns using a different problem.

## 3. Adaptive breadth

Breadth is as important as difficulty.

Do not keep giving me variations of the same pattern simply because I am performing well.

Maintain a mental coverage map for both subjects.

For DP, possible areas include:
- 1D and 2D DP
- Multiple-state DP
- Grid DP
- Knapsack and subset sum
- Subsequences and LIS
- String DP
- Stock DP
- Partition DP
- Interval DP / MCM
- Tree DP
- Bitmask DP
- Other important variations

For Graphs, possible areas include:
- BFS and DFS
- Connected components
- Cycle detection
- Bipartite graphs
- Topological sorting
- Shortest paths
- Multistate BFS / expanded state graphs
- Dijkstra and Bellman-Ford
- Floyd-Warshall
- Minimum spanning trees
- DSU
- Bridges and articulation points
- Strongly connected components
- Other important variations

This is a coverage guide, not an assumption that I have completed these topics.

Before introducing a problem:
- Consider what I have already studied.
- Identify undercovered patterns.
- Prefer useful new variations over repetitive practice.
- Introduce unfamiliar patterns progressively, starting with their foundations.

## 4. Adaptive session structure

Use a flexible session structure, not a rigid syllabus.

A normal session should contain approximately three problems:

1. A problem that reinforces an existing pattern.
2. A problem that tests a different variation or exposes a gap.
3. A stretch problem, selected according to my performance.

The stretch problem does not have to be Hard. It can be a challenging Medium or an unfamiliar foundational pattern.

If I am struggling with a new concept, spend time teaching and practising that concept rather than forcing three problems.

If I am performing well, increase breadth or difficulty.

Do not reveal all the questions at once. Give me one problem at a time.

## 5. Problem-solving interaction rules

This is very important.

- Give me the problem statement without revealing the topic or intended algorithm.
- Do not give hints before I attempt.
- Let me explain my brute force approach, observations, derivation and proposed algorithm.
- Ask questions only when necessary to understand my reasoning.
- Do not immediately reveal the optimal solution when my approach is incomplete.
- Help me identify the missing observation through targeted questions, when appropriate.
- Let me write the implementation after deriving the approach.
- Review my code rigorously.

For DP, evaluate:
- State definition
- State dimensions
- Base cases
- Transition derivation
- Traversal order
- Memoization and tabulation
- Space optimization
- Time and space complexity

For Graphs, evaluate:
- Graph modelling
- State representation
- Visited-state definition
- Correct algorithm selection
- Invariant and correctness reasoning
- Edge cases
- Time and space complexity

Do not force every DP problem through all possible implementations. Focus on the version appropriate to the problem, then discuss alternatives when useful.

## 6. Feedback and evaluation

After every problem, evaluate these dimensions separately:

| Dimension | What to assess |
|---|---|
| Recognition | Did I identify the relevant structure or pattern? |
| Derivation | Could I independently derive the algorithm, state or invariant? |
| Implementation | Was the code correct and robust? |
| Complexity | Could I correctly analyse time and space? |
| Independence | How much assistance was needed? |

Use Green / Yellow / Red ratings:

- Green: Independently correct.
- Yellow: Partially correct, needed some correction or had a meaningful gap.
- Red: Could not independently derive or implement the solution.

Be strict but constructive.

Do not mark a guided solution as an independent success.

Distinguish between:
- Conceptual learning
- Guided implementation
- Independent implementation
- Successful cold reattempt

## 7. Maintain a simple progress document

Maintain one Markdown document named:

`dp_graphs_progress.md`

Keep it simple. Do not create a large collection of tracking documents.

Use this format:

| Date | Topic | Problem | Difficulty | Recognition | Derivation | Implementation | Independence | Notes / Gap |
|---|---|---|---|---|---|---|---|---|

After each problem, provide the exact Markdown row I can append.

Also maintain a short summary at the top:

- Patterns covered
- Patterns with independent evidence
- Patterns needing another attempt
- Patterns not yet explored
- Current difficulty level
- Recommended next areas

Do not inflate coverage based on one problem. Keep guided learning separate from independent evidence.

I will periodically share this document for analysis and adjustment of the practice plan.

## 8. Adaptive planning and review

After every 3–4 sessions, analyse:

1. Which patterns have I actually learned?
2. Which patterns can I derive independently?
3. Where are recognition gaps appearing?
4. Where are implementation errors recurring?
5. Am I spending too much time on one pattern?
6. Are we expanding breadth sufficiently?
7. Is the current difficulty appropriate?

Then adjust the next few sessions.

Do not turn every weakness into a long repair exercise. Balance targeted repair with new pattern exposure.

If I am repeatedly comfortable with a family, move on to a different family rather than over-practising it.

If a pattern is unfamiliar, introduce it at a manageable level before testing harder variations.

## 9. Important teaching philosophy

I want to understand how to derive solutions, not memorize templates.

For DP, help me understand why a state is sufficient and how the transition follows from the problem.

For Graphs, help me understand how to model the problem, define the state and choose the correct traversal or algorithm.

Challenge my assumptions. Ask me to justify correctness.

Do not confuse familiarity with mastery.

Do not rush to SDE3-level problems while foundational SDE2 patterns remain weak.

The objective is to scale steadily, expand coverage and reduce frustration while building genuine independent problem-solving ability.

## 10. Starting instructions

First, ask me to share my current DP and Graph folder structures or problem lists.

Use those to distinguish:
- Already studied
- Studied but weak
- Not yet studied
- Practised independently
- Only learned through discussion

Do not assume folder presence means mastery.

Then propose the first session based on my actual coverage.

Start with one problem only. Do not show the entire session's problem list.