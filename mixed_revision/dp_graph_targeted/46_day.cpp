/*
============================================
dec 21
    last dec 17
============================================
dp and graph focus
============================================

Problem 2 — Distinct Subsequences

Given two strings s and t, return the number of distinct subsequences 
of s which equal t.

A subsequence is formed by deleting zero or more characters without 
changing the relative order of the remaining characters.

s = "rabbbit"
t = "rabbit"

Output: 3

s = "babgbag"
t = "bag"

Output: 5


approach
    we define the recurrence using a pick and skip approach
        f(i,j)
            count of subsequences for 
            if char matches for both move ahead for both strings
                then at the end if i == j, means we matched all chars
            if theres a mismatch, try to move i and j ahead while fixing the other

            if(i == end)
                return j == end

            if(j == end)
                return 0

            pick = 0
            if(s[i] == s[j])
                pick = f(i+1, j+1)
            else
                skip1 = f(i+1,j)
                skip2 = f(i,j+1)

            return pick + skip1 + skip2
code:
// 2^s, s stack space
int f(int i, int j, string &s, string &t) {
    int n = s.size();
    int m = t.size();

    // consumed everything from j
    if(j == m)
        return 1;

    // consumed everything from i, check is j was consumed
    if(i == n)
        return j == m;

    int pick = 0;    
    if(s[i] == t[j]) {
        pick = f(i+1, j+1, s, t);
    }
    
    int skip = f(i+1, j, s, t);    
    return pick + skip;
}

int countSubSequences1(string &s, string &t) {
    return f(0, 0, s, t);
}

memoization
    i range 0..n-1
    j range 0..m-1

total states
    i*j
time
    len(s) * len(t)
space
    len(s) * len(t)

    stack
        len(s)


int memo(int i, int j, string &s, string &t, vector<vector<int>> &dp) {
    int n = s.size();
    int m = t.size();

    // consumed everything from j
    if(j == m)
        return 1;

    // consumed everything from i, check is j was consumed
    if(i == n)
        return j == m;

    if(dp[i][j] != -1)
        return dp[i][j];

    int pick = 0;    
    if(s[i] == t[j]) {
        pick = memo(i+1, j+1, s, t, dp);
    }
    
    int skip = memo(i+1, j, s, t, dp);
    return dp[i][j] = pick + skip;
}
int countSubSequences2(string &s, string &t) {
    int n = s.size();
    int m = t.size();
    vector<vector<int>> dp(n, vector<int>(m, -1));
    return memo(0, 0, s, t, dp);
}

tabulation
    pick = 0
    if match
        pick = dp[i+1][j+1]
    skip = dp[i+1][j]
    dp[i][j] = max(pick, skip)

    we depend on i+1, j+1
        we need to start backwards

time
    n*m
space
    n*m

int countSubSequences3(string &s, string &t) {
    int n = s.size();
    int m = t.size();
    vector<vector<int>> dp(n+1, vector<int>(m+1, 0));
    
    // every j==m is 1, and dp[n][m]=1
    for(int i=0;i<=n; i++)
        dp[i][m] = 1;

    for(int i=n-1; i>=0; i--) {
        for(int j=m-1; j>=0; j--) {

            int pick = 0;    
            if(s[i] == t[j]) {
                pick = dp[i+1][j+1];
            }
            
            int skip = dp[i+1][j];
            dp[i][j] = pick + skip;
        }
    }
    return dp[0][0];
}

single row compression
    when char match we want the digonal value
    else next row
    each starting diagonal is 1

time
    n*m
space
    m

int countSubSequences4 (string &s, string &t) {
    int n = s.size();
    int m = t.size();
    // vector<vector<int>> dp(n+1, 
    vector<int> dp(m+1, 0);
    
    // every j==m is 1, and dp[n][m]=1
    dp[m] = 1;

    for(int i=n-1; i>=0; i--) {
        int diag = 1;
        for(int j=m-1; j>=0; j--) {

            int old = dp[j];

            int pick = 0;
            if(s[i] == t[j]) {
                pick = diag;
            }
            
            int skip = dp[j];
            dp[j] = pick + skip;
            diag = old;
        }
    }
    return dp[0];
}


============================================
problem 3
============================================

burst ballons

approach
    we use the classic interval dp approach
        
    here we use a backward approach where we burst the last ballon and work backwards
    this ensures that we dont have to erase elements and carry expensive copies of the array as state
    1[ballons]1

    we append 1 to 2 ends of the array

    then 
    f(i,j)

        if(i>j) return 0

        for k in range of i..j
            cost = nums[i-1] * nums[k] * nums[j+1]
            best = max(best, cost + f(i,k-1) + f(k+1, j))
        return best

*/
#include <vector>
#include <assert.h>
#include <climits>
#include <string>
using namespace std;


int f(int i, int j, vector<int> &nums) {
    if(i > j)
        return 0;

    int best = INT_MIN;
    for(int k=i; k<=j; k++) {
        int cost = nums[i-1] * nums[k] * nums[j+1];
        int total = cost + f(i, k-1, nums) + f(k+1, j, nums);
        best = max(best, total);
    }
    return best;
}

int burstBallons1(vector<int> &nums) {
    int n = nums.size();
    vector<int> a(n+2, 1);
    for(int i=0; i<n; i++) {
        a[i+1] = nums[i];
    }
        
    return f(1, n, a);
}

int memo(int i, int j, vector<int> &a, vector<vector<int>> &dp) {
    if(i > j)
        return 0;

    if(dp[i][j] != -1)
        return dp[i][j];

    int best = INT_MIN;
    for(int k=i; k<=j; k++) {
        int cost = a[i-1] * a[k] * a[j+1];
        int total = cost + memo(i, k-1, a, dp) + memo(k+1, j, a, dp);
        best = max(best, total);
    }
    return dp[i][j] = best;
}
int burstBallons2(vector<int> &nums) {
    int n = nums.size();
    vector<int> a(n+2, 1);
    for(int i=0; i<n; i++) {
        a[i+1] = nums[i];
    }
    
    vector<vector<int>> dp(n+2, vector<int>(n+2, -1));

    return memo(1, n, a, dp);
}

/*
tabulation
    square dp table of n+2 * n+2

    
        |  1  1  2  3  4  1
        |  0  1  2  3  4  5
    ----|---------------------
    1 0 | 
    1 1 |     1
    2 2 |        2
    3 3 |           3 10 
    4 4 |              4
    1 5 |         

    
    f(3,4) = 2*3*1 + f(3,2) + f(4,4)
            = 6 + 0 + 4
           = 8 + 3 + 0

    int best = ...
    for(int k=i; k<=j; k++) {
        int cost = a[i-1] * a[k] * a[j+1];
        int total = cost + dp[i][k-1] dp[k+1][j]
        best = ...
    }
    return dp[i][j] = best;
*/
int burstBallons3(vector<int> &nums) {
    int n = nums.size();
    vector<int> a(n+2, 1);
    for(int i=0; i<n; i++) {
        a[i+1] = nums[i];
    }
    
    vector<vector<int>> dp(n+2, vector<int>(n+2, 0));

    for(int i=n; i>=1; i--) {
        for(int j=i; j<=n; j++) {
            int best = INT_MIN;
            for(int k=i; k<=j; k++) {
                int cost = a[i-1] * a[k] * a[j+1];
                int total = cost + dp[i][k-1] + dp[k+1][j];
                best = max(best, total);
            }
            dp[i][j] = best;
        }
    }
    return dp[1][n];
}

int main() {
    vector<int> nums;
    nums = {3,1,5,8};
    // auto x = burstBallons1(nums);
    assert(burstBallons1(nums) == 167);
    assert(burstBallons2(nums) == 167);
    assert(burstBallons3(nums) == 167);

    nums = {1, 2, 3, 4};
    assert(burstBallons1(nums) == 40);
    assert(burstBallons2(nums) == 40);
    assert(burstBallons3(nums) == 40);
    return 0;
}
