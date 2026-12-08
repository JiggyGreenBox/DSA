DSA/
└── data_structure_design/
    ├── insert_delete_getrandom.cpp
    ├── lru_cache.cpp
    ├── min_stack.cpp
    ├── design_hashmap.cpp
    └── randomized_collection.cpp


LC 380 — Insert Delete GetRandom
LC 381 — Insert Delete GetRandom O(1) — Duplicates allowed
LC 146 — LRU Cache

LC 460 — LFU Cache
LC 2034 — Stock Price Fluctuation
LC 981 — Time Based Key-Value Store:


derive dont memorize
    need to combine DS for these problems

    1. insert / delete / getRandom 
        insert O(1)
        delete O(1)
        getRandom O(1)


    2. randomized collection
        duplicates allowed
        tracking multiple indexes
        maintaining O(1) operations

    3. LRU cache
        O(1) lookup
        O(1) inserting
        O(1) eviction by policy

    4. Min Stack
        O(1) push / pop / top
        O(1) retrieve minimum
        aux stack vs encoded values

    5. Design Hashmap
        hash functions
        collision handling
        seperate chaining
        bucket management

no DS gives us everything
    array 
        O(1) access, O(n) delete in middle
    hashmap
        O(1) access, no random index
    doubly linked list
        O(1) deletion with node, O(n) lookup

    set
        O(1) lookup, no random indexing


