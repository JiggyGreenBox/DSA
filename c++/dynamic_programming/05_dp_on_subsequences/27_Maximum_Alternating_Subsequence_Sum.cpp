/*
https://leetcode.com/problems/maximum-alternating-subsequence-sum/

max alternating sum

    find max sum of subarray
        where even idx of subarray adds a positive sum
        and neg idx of subarray subtracts a sum

        find max


    we can have the recurrence as:
    f(idx, sum, size)
        mult = 1;
        if(size & 1)
            mult = -1;

        pick = 0
        if(nums[idx] <= sum)
            pick = f(idx+1, sum+(nums[idx]*mult), size+1)

        skip = f(idx+1, sum, size)

        return max(pick, skip)
*/
#include <vector>
#include <numeric>
#include <assert.h>
using namespace std;

// 2^n time
// n stack space
int f(int i, bool add, vector<int> &nums) {

    if(i == nums.size())
        return 0;
    
    int mult = (add) ? 1 : -1;

    int pick = 0;
    int num = nums[i] * mult;

    pick = num + f(i+1, !add, nums);

    int skip = f(i+1, add, nums);

    return max(pick, skip);
}

int maxSum1(vector<int> &nums) {
    return f(0, true, nums);
}

// memo range
//      idx 0..n-1
//      sum 0..maxsum
int memo(
    int i,
    bool add, 
    vector<int> &nums,
    vector<vector<int>> &dp) 
{
    if(i == nums.size())
        return 0;

    if(dp[i][add] != -1)
        return dp[i][add];
    
    int mult = (add) ? 1 : -1;

    int pick = 0;
    int num = nums[i] * mult;
    // if(num > sum)
    pick = num + memo(i+1, !add, nums, dp);

    int skip = memo(i+1, add, nums, dp);

    return dp[i][add] = max(pick, skip);
}

int maxSum2(vector<int> &nums) {    
    // [idx][T/F]
    vector<vector<int>> dp(nums.size(), vector<int>(2, -1));
    return memo(0, true, nums, dp);
}

/*
tabulation
    for both pick and skip
        we need i+1 to be computed
    at i == n
        return 0
        
    for each pick we flip the bool state

    time
        2*n
    space
        2*n
*/
int maxSum3(vector<int> &nums) {    

    int n = nums.size();

    // [idx][T/F]
    vector<vector<int>> dp(n+1, vector<int>(2, 0));

    

    for(int i=n-1; i>=0; i--) {
        for(int add=0; add<=1; add++) {

            int mult = (add) ? 1 : -1;
            
            int sum = nums[i] * mult;

            int pick = sum + dp[i+1][!add];

            int skip = dp[i+1][add];

            dp[i][add] = max(pick, skip);
        }
    }

    return dp[0][1];
}
/*
space optimize
    we only need the next row
*/
int maxSum4(vector<int> &nums) {
    int n = nums.size();

    // [idx][T/F]    
    
    vector<int> curr(2, 0);
    vector<int> next(2, 0);

    // for(int i=n-1; i>=0; i--) {
    //     for(int add=0; add<=1; add++) {

    //         int mult = (add) ? 1 : -1;
            
    //         int sum = nums[i] * mult;

    //         int pick = sum + next[!add];

    //         int skip = next[add];

    //         curr[add] = max(pick, skip);
    //     }
    //     next = curr;
    // }

    for(int i=n-1; i>=0; i--) {
        
        curr[1] = max(nums[i] + next[0], next[1]);
        curr[0] = max(-nums[i] + next[1], next[0]);
        
        next = curr;
    }

    return next[1];
}

int maxSum5(vector<int> &nums) {
    int n = nums.size();

    // [idx][T/F]    
    
    vector<int> curr(2, 0);
    vector<int> next(2, 0);
    int nextAdd = 0;
    int nextSub = 0;
    

    for(int i=n-1; i>=0; i--) {
        // we have 2 states add=0, add=1

        int currAdd = max(nums[i] + nextSub, nextAdd);        
        int currSub = max(-nums[i] + nextAdd, nextSub);

        nextAdd = currAdd;
        nextSub = currSub;
    }

    return nextAdd;
}


int main() {


    vector<int> nums;
    nums = {4, 2, 5, 3};
    // Output: 7
    auto x = maxSum1(nums);
    assert(maxSum1(nums) == 7);
    assert(maxSum2(nums) == 7);
    assert(maxSum3(nums) == 7);
    assert(maxSum4(nums) == 7);
    assert(maxSum5(nums) == 7);

    nums = {5, 6, 7, 8};
    // Output: 8
    x = maxSum1(nums);
    assert(maxSum1(nums) == 8);
    assert(maxSum2(nums) == 8);
    assert(maxSum3(nums) == 8);
    assert(maxSum4(nums) == 8);
    assert(maxSum5(nums) == 8);

    nums = {6, 2, 1, 2, 4, 5};
    // Output: 10
    x = maxSum1(nums);
    assert(maxSum1(nums) == 10);
    assert(maxSum2(nums) == 10);
    assert(maxSum3(nums) == 10);
    assert(maxSum4(nums) == 10);
    assert(maxSum5(nums) == 10);

    return 0;
}