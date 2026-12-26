/*
LC 146 — LRU Cache

    we have a cache of size 3
    insert 1, 2, 3
        3-2-1 is the order

    get 1
        1-3-2

    now insert 4
        4-1-3
            we evict 2

    for insert and get in O(1)
        a unordered_map seems to be the correct choice

        but we cant figure which was the last accessed element

    we could use a vector to order according to access with vector<pair<int,int>>
        but random delete and insert into vector is O(n) cost per operation

    random delete and insert is offered by a doubly linked list
        we store mpp<int, Node*>

        Node {
            int val;
            Node *prev, *next;
        }

    mpp<key, node*>
    DLL  head->node1->node2->node3->tail

    we use a dummy head and dummy tail
        we we dont have special cases

    we derive the helper operations for the DLL
        removeNode(Node* node)
            prev = node.prev
            next = node.next

            prev->next = next
            next->prev = prev

        insertBeforeTail(node* node)
            prev = tail.prev

            prev->next = node
            node->prev = prev

            node->next = tail
            tail->prev = node

        moveToTail
            remove node
            insert before tail

        getLRU
            return head->next
*/