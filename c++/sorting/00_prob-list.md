01_count_inversions.cpp          ← HIGH
02_reverse_pairs.cpp             ← HIGH
03_sort_an_array.cpp             ← optional
04_kth_largest_element.cpp       ← optional
05_merge_intervals.cpp           ← HIGH, but could live in Greedy

yellow
    LC 347 follow-up
    count inversions
        mid-i+1
    reverse pairs? 2x one LC 493
        fix i
            j++ when n[i] > 2*n[j]
        count += j-mid+1
red
    LC 327 — Count of Range Sum


maybe red
    Area	                    Target
    Merge-sort counting	        LC 327, LC 2426
    STL and comparators	        LC 179, LC 451
    Sorting + two pointers	    LC 15, 16, 18
    Intervals and sweep line	LC 56, 435, 253
    Greedy + sorting	        LC 406, 857
    Quickselect	                LC 215, 973
    Heap vs sorting	            LC 347, 373
    Advanced applications	    LC 354, LC 1235