/*
Palindrome partitioning II


Given a string s, partition s such that every substring of the 
partition is a palindrome.Return the minimum cuts needed for a 
palindrome partitioning of s.

Example 1:
Input : s = "aab"

Output : 1

Explanation : The palindrome partitioning ["aa", "b"] could be 
produced using 1 cut.

Example 2:
Input : s = "abaaba"

Output : 0

Explanation : The complete string can be considered as a partition as 
the string itself is palindrome.

There are other ways to partition the string but it requires more 
number of cuts.
*/

/*
approach
    we want least amount of cuts
    since each char can be palindrome on its own
        the max is n
        least is 0

    f(i,j)
        best = n
        for k=i..j
            best = min(f(i,k) + f(k+1,j))
        return best


    very close the actual code

    f(i,j)

        for k=i..j
            if palindrome i.k
                total = 1 + f(k+1, j)
                best = ...

        return best
    
*/


#include <iostream>
#include <string>
#include <vector>
#include <climits>
#include <assert.h>
using namespace std;

// O(n)
bool isPalindrome(int i, int k, string &s) {
    while(i < k) {
        if(s[i] != s[k])
            return false;
        i++;
        k--;
    }
    return true;
}

// n*2^n time
// n stack space
int f(int i, int j, string &s) {
    if(i > j)
        return -1;

    int best = INT_MAX;
    for(int k=i; k<=j; k++) {
        if(isPalindrome(i,k,s)) {
            int total = 1 + f(k+1, j, s);
            best = min(best, total);
        }
    }
    return best;
}

int minCut1(string &s) {
    return f(0, s.size()-1, s);
}

int memo(int i, int j, string &s, vector<vector<int>> &dp) {
    if(i > j)
        return -1;

    if(dp[i][j] != -1)
        return dp[i][j];

    int best = INT_MAX;
    for(int k=i; k<=j; k++) {
        if(isPalindrome(i,k,s)) {
            int total = 1 + memo(k+1, j, s, dp);
            best = min(best, total);
        }
    }
    return dp[i][j] = best;
}
int minCut2(string &s) {
    int n = s.size();
    vector<vector<int>> dp(n, vector<int>(n, -1));
    return memo(0, s.size()-1, s, dp);
}

/*
compared to recursion or 2dp memo
j remains the same for each call
it is not a part of the state
*/
int memo2(int i, string &s, vector<int> &dp) {
    int n = s.size();
    if(i >= n)
        return -1; // we are returning cuts, if the entire string is a palin, we return 1 + (-1) == 0, 0 cuts

    if(dp[i] != -1)
        return dp[i];

    int best = INT_MAX;
    for(int k=i; k<n; k++) {
        if(isPalindrome(i,k,s)) {
            int total = 1 + memo2(k+1, s, dp);
            best = min(best, total);
        }
    }
    return dp[i] = best;
}
int minCut3(string &s) {
    int n = s.size();
    vector<int> dp (n, -1);
    return memo2(0, s, dp);
}

/*
tabulation
    we are already 1dp
    j is fixed and for i,k we need dp[k+1]
    so we iterate i backwards
*/
int minCut4(string &s) {
    int n = s.size();
    vector<int> dp (n+1, 0);

    dp[n] = -1;
    
    int j = n-1;
    for(int i=j; i>=0; i--) {
        int best = INT_MAX;
        for(int k=i; k<=j; k++) {
            if(isPalindrome(i, k, s)) {
                // int total = 1 + memo2(k+1, s, dp);
                int total = 1 + dp[k+1];
                best = min(best, total);
            }
        }
        dp[i] = best;
    }
    return dp[0];
}

// TODO - precompute palindromes to reduces n^3 to n^2

int main() {
    string s = "aab";
    assert(minCut1(s) == 1);
    assert(minCut2(s) == 1);
    assert(minCut3(s) == 1);
    assert(minCut4(s) == 1);    

    s = "abaaba";
    assert(minCut1(s) == 0);
    assert(minCut2(s) == 0);
    assert(minCut3(s) == 0);
    assert(minCut4(s) == 0);

    s = "a";
    assert(minCut1(s) == 0);
    assert(minCut2(s) == 0);
    assert(minCut3(s) == 0);
    assert(minCut4(s) == 0);

    s = "abc";
    assert(minCut1(s) == 2);
    assert(minCut2(s) == 2);
    assert(minCut3(s) == 2);
    assert(minCut4(s) == 2);

    s = "aabb";
    assert(minCut1(s) == 1);
    assert(minCut2(s) == 1);
    assert(minCut3(s) == 1);
    assert(minCut4(s) == 1);


    return 0;
}
