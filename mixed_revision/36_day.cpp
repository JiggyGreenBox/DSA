/*
============================================
nov 30
    last nov 27
============================================
Problem 1
============================================

Reorder List LC 143 (medium)

You are given the head of a singly linked list.

Reorder the list so that its nodes appear in this order:

    L_0 -> L_n -> L_1 -> L_{n-1} -> L_2 -> L_{n-2} -> ...


Input:  1 -> 2 -> 3 -> 4
Output: 1 -> 4 -> 2 -> 3

Input:  1 -> 2 -> 3 -> 4 -> 5
Output: 1 -> 5 -> 2 -> 4 -> 3


- Number of nodes: 1 to 50,000
- Node values: 1 to 1000


approach
    we have a 0 idx list
        then the order expected is 0,n-1,1,n-2,2,n-3

        so we need to reverse half the list

    use slow and fast
        then reverse from slow->next

        0 1 2 3 4 5
            s
                f

        0 1 2 3 4
            s
                f

    f0 = head
    f1 = f0.next

    s0 = slow.next
    s1 = s0.next

    while(f0 && s0)
        f1 = ...
        s1 = ...

        f0->next = s0
        s0->next = f1

        f0 = f1
        s0 = s1

code
    struct Node {
        int val;
        Node* next;
        Node(int val) : val(val), next(nullptr) {}
    };

    Node* rearrange(Node* head) {
        if(!head)
            return nullptr;

        // 1. get slow to middle
        Node* slow = head;
        Node* fast = head;

        while(fast->next && fast->next->next) {
            slow = slow->next;
            fast = fast->next->next;
        }

        // 2. reverse from slow->next to end
        Node* prev = nullptr;
        Node* curr = slow->next;
        while(curr) {
            Node* next = curr->next;
            curr->next = prev;
            prev = curr;
            curr = next;        
        }    
        // slow->next = prev; // dont connect them
        slow->next = nullptr; // disconnect both sides

        Node* f0 = head; // first
        Node* s0 = prev; // second
        
        // 3. rewire pointers
        while(f0 && s0) {
            Node* f1 = f0->next;
            Node* s1 = s0->next;

            f0->next = s0;
            s0->next = f1;

            f0 = f1;
            s0 = s1;
        }
        return head;
    }



    int main() {
        Node* head = new Node(1);
        head->next = new Node(2);
        head->next->next = new Node(3);
        head->next->next->next = new Node(4);
        head->next->next->next->next = new Node(5);

        head = rearrange(head);

        return 0;
    }

============================================
Problem 2
============================================

Given an integer array nums and an integer k, return the number of 
subarrays whose bitwise XOR is equal to k.

A subarray is a contiguous, non-empty sequence of elements.


Input: nums = [4, 2, 2, 6, 4], k = 6
Output: 4

Input: nums = [5, 6, 7, 8, 9], k = 5
Output: 2


instead of sum(i,j) == k
    we want XOR(i..j) == k

    we can have a prefix xorr array
    then
        xor(i,j) = prefix[r+1] ^ prefix[l]

        prefix[r+1] ^ prefix[l] == k

time O(n) space O(n)

code

    int numSub(vector<int> &nums, int k) {

        int n = nums.size();
        if(n == 0)
            return 0;

        unordered_map<int, long long> mpp; // xor, count
        mpp[0] = 1;
        long long count = 0;
        int prefix = 0;

        for(int i=0; i<n; i++) {
            prefix ^= nums[i];

            int search = prefix ^ k;

            auto it = mpp.find(search);
            
            if(it != mpp.end()) {
                count += it->second;
            }

            mpp[prefix]++;
        }
        return count;
    }

follow up
    Suppose nums contains negative integers too.

    Would your algorithm still work? What changes, if anything, would you 
    make to the implementation?
        yes negative numbers dont require modifications for xorr in c++

    why is count long long?
        total subarrays = n(n+1) / 2
        (2*10^5)^2 = 2*10^10 exceeds int limit


============================================
Problem 3
============================================
Longest Subarray with Sum K

    we want subsum == k
    can contain neg/pos nums

    sliding window is not applicable with neg nums

    we need to store prefix in a prefix array for easy queries

    subsum(i,j) = prefix[j+1] - prefix[i]

    prefix[j+1] - prefix[i] = k
    prefix[i] = prefix[j+1] - k
        search for old (prefix[i]) in map    

    we store this in a hashmap with index
        then len = j-i

    since we want longest, we only store the first occurance

    n == 2*10^5
    max(num[i]) == 10^9

    max(sum) == 2*10^5 * 10^9
    == 2*10^14 , need long long

On time
On space
*/
#include <vector>
#include <assert.h>
#include <unordered_map>
using namespace std;

int maxSub(vector<int> &nums, int k) {

    int n = nums.size();
    if(n == 0)
        return 0;

    unordered_map<long long, int> mpp; // sum, idx
    mpp[0] = -1;

    int max_len = 0;
    long long prefix = 0;

    for(int i=0; i<n; i++) {
        prefix += nums[i];

        auto it = mpp.find(prefix - k);
        if(it != mpp.end()) {
            max_len = max(max_len, i - it->second);
        }
        else {
            mpp[prefix] = i;
        }
    }
    return max_len;
}

int main() {
    vector<int> nums;    
    int k = 2;
    nums = {1,1,1};
    assert(maxSub(nums, k) == 2);
    return 0;
}

