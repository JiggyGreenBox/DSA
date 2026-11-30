/*
============================================
nov 27
    last nov 26
============================================
Problem 1
============================================
You are given the root of a binary tree.

Return the maximum path sum of any non-empty path in the tree.

    approach
        at each node 
        check left sum and right sum
        add curr node

        we use this to track max

        to pass to the parent, we either choose the leftsum or rightsum
        which ever is larger plus the current node

    time complexity
        O(n) time each node is visited once
        O(h) stack space worse case
            h is tree height
            logn for balanced
            n for skewed tree
code
    struct TreeNode{
        int val;
        TreeNode *left;
        TreeNode *right;
        TreeNode(int val) : val(val), left(nullptr), right(nullptr) {}
    };

    int helper(TreeNode *node, int &maxSum) {
        if(!node)
            return 0;

        int leftSum = max(0, helper(node->left, maxSum)); // discard negative nodes or negative sums
        int rightSum = max(0, helper(node->right, maxSum));

        int curSum = (node->val + leftSum + rightSum);

        maxSum = max(maxSum, curSum);
        
        return node->val + max(leftSum, rightSum);
    }

    int maxPathSum(TreeNode *root) {
        if(!root)
            return 0;

        
        int maxSum = INT_MIN;
        helper(root, maxSum);
        return maxSum;
    }

    int main() {
        TreeNode *root = new TreeNode(1);
        root->left = new TreeNode(3);
        root->right = new TreeNode(200);
        root->left->left = new TreeNode(1);
        root->left->right = new TreeNode(100);

        auto x = maxPathSum(root);
        return 0;
    }

============================================
Problem 2
============================================

You are given an array of integers nums and an integer k.

Return the length of the longest contiguous subarray whose sum is exactly k.

Constraints:
- 1 <= nums.length <= 2 * 10^5
- -10^9 <= nums[i] <= 10^9
- -10^9 <= k <= 10^9
Explain your approach first. Don't code yet.


approach
    we want a subarray with sum == k
    and we want the longest out of these

    since the numbers can be negative we cant use a sliding window
    monotonic property breaks for negative nums

    we use prefix vector or a running prefix
    and a hashmap to store the index

    sum(i,j) == prefix[j+1] - prefix[i] == k

    prefix[i] == prefix[j+1] - k
        then the len is j-i

    since we want longest only update prefix indexes when a new prefix is found

    time O(n) time
    space O(n) space


code
    int longestSubWithSumK(vector<int> &nums, int k) {
        int n = nums.size();
        if(n == 0)
            return 0;

        unordered_map<long long, int> mpp;
        mpp[0] = -1;

        int max_len = 0;
        long long prefix = 0;
        for(int i=0; i<n; i++) {

            prefix += nums[i];

            long long search = (prefix - k); // negative guard        

            auto it = mpp.find(search);
            if(it != mpp.end()) {
                max_len = max(max_len, i - it->second);
            } 
            else {
                mpp[prefix] = i;
            }
        }
        return max_len;
    }

============================================
Problem 3
============================================

You are given an array of integers nums.

Return the length of the longest subarray containing at most two distinct values.

A subarray must be contiguous.

nums = {1, 2, 1, 2, 3, 3, 2}
4


The array can contain negative numbers, zero, and duplicates.


approach

    brute force
        generate every subarray
            check distinct chars, if 2 track len

    better
    we can store numbers in a hashmap / set
    
    when the set.size > 2
        shrink from left

    track max-len


    O(n) time
    O(n) space
*/
#include <vector>
#include <climits>
#include <unordered_map>
#include <unordered_set>
using namespace std;


int longestSub(vector<int> &nums) {
    unordered_map<int, int> mpp;

    int l = 0;
    int best = 0;
    for(int r=0; r<nums.size(); r++) {

        mpp[nums[r]]++;

        while(mpp.size() > 2) {
            int num = nums[l];
            mpp[num]--;
            if(mpp[num] == 0) {
                mpp.erase(num);
            }
            l++;
        }
        best = max(best, r-l+1);
    }
    return best;
}

int main() {
    
    vector<int> nums = {1, 2, 1, 2, 3, 3, 2};
    auto x = longestSub(nums);

    return 0;
}