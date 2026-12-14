* Stock I
* Stock II
* Stock III
* Stock with Fee

Best Time to Buy and Sell Stock with Cooldown — LC 309
Best Time to Buy and Sell Stock IV — LC 188

* `15b_Best_Time_to_Buy_and_Sell_Stock_IV.cpp` (LeetCode 188 - `k` transactions allowed)
* `15c_Best_Time_to_Buy_and_Sell_Stock_with_Cooldown.cpp` (LeetCode 309 - state machine transition)


#### In `06_LIS/`:

* `32b_Russian_Doll_Envelopes.cpp` (LeetCode 354 - 2D LIS optimized to $O(N \log N)$)


#### `07_dp_on_strings/`

You currently have this folder empty. String DP is heavily asked in FAANG interviews.

* `33_Longest_Common_Subsequence.cpp` (LeetCode 1143)
* `34_Print_Longest_Common_Subsequence.cpp`
* `35_Longest_Common_Substring.cpp`
* `36_Longest_Palindromic_Subsequence.cpp` (LeetCode 516)
* `37_Minimum_Insertions_Deletions_to_Convert_String_A_to_B.cpp` (LeetCode 583)
* `38_Shortest_Common_Supersequence.cpp` (LeetCode 1092)
* `39_Distinct_Subsequences.cpp` (LeetCode 115)
* `40_Edit_Distance.cpp` (LeetCode 72)
* `41_Wildcard_Matching.cpp` (LeetCode 44)
* `42_Regular_Expression_Matching.cpp` (LeetCode 10)

#### `08_mcm_dp/` (Interval DP)

* `43_Matrix_Chain_Multiplication.cpp` (Standard GFG / MCM base)
* `44_Minimum_Cost_to_Cut_a_Stick.cpp` (LeetCode 1547)
* `45_Burst_Balloons.cpp` (LeetCode 312)
* `46_Evaluate_Boolean_Expression_to_True.cpp`
* `47_Palindrome_Partitioning_II.cpp` (LeetCode 132)
* `48_Strange_Printer.cpp` (LeetCode 664)

Matrix Chain Multiplication
LC 1039 — Minimum Score Triangulation
LC 312 — Burst Balloons (cold reattempt)


├── 09_dp_on_trees
│   ├── 49_Diameter_of_Binary_Tree.cpp (LC 543)
│   ├── 50_Binary_Tree_Maximum_Path_Sum.cpp (LC 124)
│   ├── 51_House_Robber_III.cpp (LC 337)
│   └── 52_Re-rooting_DP_Tree_Distances.cpp (LC 834 - Sum of Distances in Tree)
├── 10_bitmask_dp
│   ├── 53_Shortest_Path_Visiting_All_Nodes.cpp (LC 847)
│   ├── 54_Matchsticks_to_Square.cpp (LC 473)
│   └── 55_Partition_to_K_Equal_Sum_Subsets.cpp (LC 698)
├── 11_digit_dp (Optional for SDE-2, Recommended for SDE-3)
│   ├── 56_Number_of_Digit_One.cpp (LC 233)
│   └── 57_Numbers_At_Most_N_Given_Digit_Set.cpp (LC 902)


yellow
    38_Shortest_common_supersequence
    39_Distinct_subsequences
        pick+skip or skip

    43_Count_Palindromic_Subsequences
        overlap count removal


red
    LC 1235 — Maximum Profit in Job Scheduling belongs to Dynamic Programming → DP on Intervals / Weighted Interval Scheduling.

    road map for this topic
        Stage 1 — LC 2054
        Stage 2 — LC 1235
        Stage 3 — LC 2008
        Stage 4 — LC 1751

        weighted_interval_scheduling/
        ├── 00_notes.md
        ├── 01_two_best_non_overlapping_events.cpp
        ├── 02_maximum_profit_job_scheduling.cpp
        ├── 03_maximum_earnings_from_taxi.cpp
        └── 04_maximum_number_of_events_ii.cpp