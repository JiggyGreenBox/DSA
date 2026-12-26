/*
============================================
dec 22
    last dec 10
============================================
Problem 1
============================================

Problem 1
Medium

Given an integer array nums and an integer k, return the k most 
frequent elements.

You may return the answer in any order.

Input: nums = [1,1,1,2,2,3], k = 2
Output: [1,2]

Input: nums = [1], k = 1
Output: [1]


approach
    use a unordered_map<num, count>

    then insert into a min-heap of size k

    time O(nlogk)
    space O(n)
*/
#include <vector>
#include <unordered_map>
#include <queue>
using namespace std;

vector<int> topKFreq(vector<int> &nums, int k) {
    unordered_map<int,int> freq;
    using P = pair<int,int>;
    priority_queue<P, vector<P>, greater<P>> pq;

    for(int num : nums) {
        freq[num]++;        
    }

    for(auto [count, num] : freq) {
        pq.push({count, num});
        if(pq.size() > k)
            pq.pop();
    }

    vector<int> ans;
    while(!pq.empty()) {
        ans.push_back(pq.top().second);
        pq.pop();
    }        

    return ans;
}

vector<int> topKFreq2(vector<int> &nums, int k) {
    unordered_map<int,int> freq;
    using P = pair<int,int>;
    priority_queue<P, vector<P>, greater<P>> pq;

    for(int num : nums) {
        freq[num]++;        
    }

    vector<vector<int>> buckets(nums.size()+1);

    for(auto [count, num] : freq)
        buckets[count].push_back(num);

    vector<int> ans;     
    for(int i = buckets.size() - 1; i>=0; i--) {
        if(!buckets[i].empty()) {
            for(int num : buckets[i]) {
                ans.push_back(num);
                k--;

                if(k == 0)
                    return ans;
            }
        }        
    }
    return ans;
}

int main() {
    vector<int> nums = {1,1,1,2,2,3};
    int k = 2;
    auto x = topKFreq(nums, k);
    x = topKFreq2(nums, k);


    nums = {1}; k = 1;
    x = topKFreq(nums, k);
    x = topKFreq2(nums, k);
    return 0;
}