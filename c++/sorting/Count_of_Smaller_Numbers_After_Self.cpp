/*
Count of Smaller Numbers After Self
    [https://leetcode.com/problems/count-of-smaller-numbers-after-self/description/]

Given an integer array nums, return an integer array counts where 
counts[i] is the number of smaller elements to the right of nums[i].

 

Example 1:

Input: nums = [5,2,6,1]
Output: [2,1,1,0]
Explanation:
To the right of 5 there are 2 smaller elements (2 and 1).
To the right of 2 there is only 1 smaller element (1).
To the right of 6 there is 1 smaller element (1).
To the right of 1 there is 0 smaller element.
Example 2:

Input: nums = [-1]
Output: [0]
Example 3:

Input: nums = [-1,-1]
Output: [0,0]
*/
#include <vector>
using namespace std;

void merge(int low, int mid, int high, vector<pair<int,int>> &pairs, vector<int> &ans) {

    vector<pair<int,int>> temp;

    int i = low;
    int j = mid+1;

    int right_count = 0;

    while(i <= mid && j <= high) {
        if(pairs[i].first <= pairs[j].first) {
            ans[pairs[i].second] += right_count;
            temp.push_back(pairs[i]);            
            i++;
        }
        else {
            temp.push_back(pairs[j]);
            right_count++;
            j++;
        }
    }

    // while(i <= mid) {
    //     temp.push_back(pairs[i]);
    //     i++;
    // }
    while(i <= mid) {
        ans[pairs[i].second] += right_count;
        temp.push_back(pairs[i]);
        i++;
    }

    while(j <= high) {
        temp.push_back(pairs[j]);
        j++;
    }

    for(int i=low; i<=high; i++) {
        pairs[i] = temp[i-low];
    }
}

void helper(int low, int high, vector<pair<int,int>> &pairs, vector<int> &ans) {

    if(low >= high)
        return;

    int mid = low + (high-low)/2;

    helper(low, mid, pairs, ans);
    helper(mid+1, high, pairs, ans);
    merge(low, mid, high, pairs, ans);
}

vector<int> countSmaller(vector<int> nums) {
    vector<pair<int,int>> pairs;
    int n = nums.size();
    for(int i=0; i<n; i++) {
        pairs.push_back({nums[i], i});
    }

    vector<int> ans(n, 0);
    helper(0, n-1, pairs, ans);
    return ans;
}

int main() {
    vector<int> nums;
    
    nums = {5,2,6,1};
    auto x = countSmaller(nums);
    nums = {-1};
    x = countSmaller(nums);
    nums = {-1,-1};
    x = countSmaller(nums);
    return 0;
}