/*
============================================
dec 10
    last dec 5
============================================
Problem 1
============================================
Partition List

Given the head of a linked list and an integer x, partition it so 
that all nodes with values less than x come before nodes with values 
greater than or equal to x.

Preserve the original relative order of nodes in both partitions.


approach
    as we iterate thru the list we have
    lessThanX
    remainingX

    x1->next = curr
    x1 = curr

    x2->next = curr
    x2 = curr

    reattach head

time O(n)
    space O(1)


code
Node* rearrange(Node* head, int X) {
    if(!head)
        return head;

    Node lessXDummy(-1);
    Node remXDummy(-1);

    Node* lessX = &lessXDummy;
    Node* remX = &remXDummy;

    Node* curr = head;

    while(curr) {
        Node* next = curr->next;
        curr->next = nullptr;

        if(curr->val < X) {
            lessX->next = curr;
            lessX = curr;
        }
        else{
            remX->next = curr;
            remX = curr;
        }
        curr = next;
    }

    lessX->next = remXDummy.next;

    return (lessXDummy.next) ? lessXDummy.next : remXDummy.next;
}


int main() {
    Node* head = construct({1,4,3,2,5,2});

    head = rearrange(head, 3);

    return 0;
}

============================================
Problem 2
============================================
Lowest Common Ancestor of a Binary Tree (LC 236)

         3
       /   \
      5     1
     / \   / \
    6  2   0  8
      / \
     7   4

        p = 5, q = 1 → LCA = 3
        p = 5, q = 4 → LCA = 5

Assume both nodes exist in the tree and node values are unique.


approach
    p is left and q is right
        curr node is the LCA
    both nodes are left
        go left
    both nodes are right
        go right

    left = 
    right = 
    if left && right
        return curr
    if left

O(n) time
    every node is visited once
O(1) space

code:
    struct Node {
        int val;
        Node* left;
        Node* right;
        Node(int val) : val(val), left(nullptr), right(nullptr) {}
    };

    Node* findLCA(Node* root, Node* p, Node* q) {
        if(!root)
            return root;

        if(root == p || root == q)
            return root;

        Node* left = findLCA(root->left, p, q);
        Node* right = findLCA(root->right, p, q);

        if(left && right)
            return root;
        
        return (left) ? left : right;
    }

    int main() {
        Node* root = new Node(3);
        root->left = new Node(5);
        root->right = new Node(1);

        root->left->left = new Node(6);
        root->left->right = new Node(2);

        root->left->right->left = new Node(7);
        root->left->right->right = new Node(4);

        root->right->left = new Node(0);
        root->right->right = new Node(8);

        Node* LCA = findLCA(root, root->left, root->left->right->right);

        return 0;
    }    

============================================
Problem 3
============================================
Maximum Profit in Job Scheduling (LC 1235)

You are given three arrays:
- startTime[i]: Start time of job i.
- endTime[i]: End time of job i.
- profit[i]: Profit earned from job i.
Each job takes place over the interval [startTime[i], endTime[i]).

You can complete multiple jobs, but you cannot take two jobs whose 
time intervals overlap.

Return the maximum profit you can earn.

startTime = [1, 2, 3, 3]
endTime   = [3, 4, 5, 6]
profit    = [50, 10, 40, 70]

Output: 120
    One optimal selection is:
    - Job 1: [1,3) → 50
    - Job 4: [3,6) → 70



Approach
    gpt suggestion model as dp recurrence

    f(idx, prev_end)
        return max profit from interval[idx] onwards

    f(idx, prev_end)
        
        auto [start, end, cost] = interval[idx];

        int pick = 0;
        if(start <= prev_end)
            pick = cost + f(idx+1, end)
        
        int skip = f(idx+1, prev_end)

        return max(pick, skip)
*/

#include <vector>
#include <queue>
#include <tuple>
#include <algorithm>
using namespace std;

int f(int idx, int prev_end, vector<tuple<int,int,int>> &intervals) {
    int n = intervals.size();
    if(idx == n)
        return 0;

    int pick = 0;
    auto &[start, end, cost] = intervals[idx];
    if(start >= prev_end) {
        pick = cost + f(idx+1, end, intervals);
    }

    int skip = f(idx+1, prev_end, intervals);
    return max(pick, skip);
}

int maxProfitJobs(
    vector<int> &startTimes, 
    vector<int> &endTimes, 
    vector<int> &profit) 
{
    int n = profit.size();
    vector<tuple<int,int,int>> intervals;
    for(int i=0; i<n; i++) {
        intervals.push_back({startTimes[i], endTimes[i], profit[i]});
    }

    sort(intervals.begin(), intervals.end(), [](const auto &a, const auto &b){
        return std::get<0>(a) < std::get<0>(b);
    });

    return f(0, -1, intervals);    
}

int main() {
    vector<int> startTime = {1, 2, 3, 3};
    vector<int> endTime   = {3, 4, 5, 6};
    vector<int> profit    = {50, 10, 40, 70};

    auto x = maxProfitJobs(startTime, endTime, profit);

    return 0;
}

