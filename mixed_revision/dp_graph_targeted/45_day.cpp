/*
============================================
dec 17
    last dec 16
============================================
dp and graph focus
============================================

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

============================================
problem 2
============================================

Maximum Sum of Non-Adjacent Elements

    Input: nums = [2, 1, 4, 9]
    Output: 11

    Explanation: Select 2 and 9.

    Input: nums = [2, 7, 9, 3, 1]
    Output: 12

    Explanation: Select 2, 9, 1.


approach
    we use a pick skip approach
    f(i)
        pick = f(i+2)
        skip = f(i+1)
        return max

code:
// 2^n time, n stack space
int f(int i, vector<int> &nums) {
    if(i >= nums.size())
        return 0;

    int pick = nums[i] + f(i+2, nums);
    int skip = f(i+1, nums);
    return max(pick, skip);
}

int maxSum1(vector<int> &nums) {
    return f(0, nums);
}

// n states, n stack space
int memo(int i, vector<int> &nums, vector<int> &dp) {
    if(i >= nums.size())
        return 0;
    
    if(dp[i] != -1)
        return dp[i];

    int pick = nums[i] + memo(i+2, nums, dp);
    int skip = memo(i+1, nums, dp);
    return dp[i] = max(pick, skip);
}

int maxSum2(vector<int> &nums) {    
    vector<int> dp(nums.size(), -1);
    return memo(0, nums, dp);
}


/*
tabulation
    we need i+1 or i+2 row

    n time
    n space

int maxSum3(vector<int> &nums) {    
    int n = nums.size();
    vector<int> dp(n+2, 0);
    
    for(int i=n-1; i>=0; i--) {
        int pick = nums[i] + dp[i+2];
        int skip = dp[i+1];
        dp[i] = max(pick, skip);   
    }
    return dp[0];
}

int maxSum4(vector<int> &nums) {    
    int n = nums.size();    
    int prev2 = 0;
    int prev1 = 0;
    
    for(int i=n-1; i>=0; i--) {
        
        int pick = nums[i] + prev2;
        int skip = prev1;
        
        int curr = max(pick, skip);   

        prev2 = prev1;
        prev1 = curr;        
    }
    return prev1;
}

============================================
problem 3
============================================
house robber

    houses are connected in a circle
        cant rob adjacent houses

    this means if we rob the first, we cant rob the last house
    we need to pass this into the state
    another option is to run the call from 0..n-2 and one from 1..n-1
    and take the max of those
code
// n time, 1 space
int maxSum4(vector<int> &nums, int start, int end) {    
    int n = nums.size();    
    int prev2 = 0;
    int prev1 = 0;
    
    for(int i=end; i>=start; i--) {
        
        int pick = nums[i] + prev2;
        int skip = prev1;
        
        int curr = max(pick, skip);   

        prev2 = prev1;
        prev1 = curr;        
    }
    return prev1;
}

// 2n time, 1 space
int houseRobber(vector<int> &nums) {
    int n = nums.size();
    if(n == 0)
        return 0;
    if(n == 1)
        return nums[0];

    return max(maxSum4(nums, 0,n-2), maxSum4(nums, 1, n-1));
}

============================================
problem 4
============================================

Problem 1 — Number of Connected Components in an Undirected Graph

n = 5
edges = [[0,1], [1,2], [3,4]]

approach 
    num of components are the num of disconnected nodes in the graph
    we try to traverse we keep a count of the amount of time we have to traverse

    we can use both dfs and bfs to do this

time
    O(V+E) for adj 
    V+E bfs

space
    V+E for adj
    V for vis

code:
int numComponents(int n, vector<pair<int,int>> &edges) {
    vector<vector<int>> adj(n);
    for(auto &e : edges) {
        adj[e.first].push_back(e.second);
        adj[e.second].push_back(e.first);
    }
    vector<int> vis(n, 0);

    int components = 0;

    for(int i=0; i<n; i++) {
        if(vis[i])
            continue;

        queue<int> q;
        q.push(i);
        vis[i] = 1;

        while(!q.empty()) {
            int node = q.front();
            q.pop();

            for(int nei : adj[node]) {
                if(!vis[nei]) {
                    vis[nei] = 1;
                    q.push(nei);
                }
            }
        }

        components++;
    }
    return components;
}
============================================
problem 5
============================================
graph is bipartite.

approach
    we try to color the graph with alternating colors
    for each nei
        if not colored color
            if not parent and we find a matching color
            return false

time complexity
    adj V+E
    dfs V+E

space
    adj V+E
    dfs
        V stack space
    vis V

// return false if graph is not bipartite
bool dfs(int node, int color, vector<vector<int>> &adj, vector<int> &vis) {
    vis[node] = color;

    for(int nei : adj[node]) {
        if(vis[nei] == -1) {
            if(!dfs(nei, !color, adj, vis))
                return false;
        }
        else if(vis[nei] == color) {
            return false;
        }
    }
    return true;
}

bool isBipartite(int n, vector<vector<int>> &edges) {
    vector<vector<int>> adj(n);
    for(auto &e : edges) {
        adj[e[0]].push_back(e[1]);
        adj[e[1]].push_back(e[0]);
    }

    vector<int> vis(n, -1);
    for(int i=0; i<n; i++) {
        if(vis[i] == -1) { // unvisited
            
            if(!dfs(i, 1, adj, vis))
                return false;
        }            
    }
    return true;
}

============================================
problem 6
============================================
num components, graph is in matrix form


approach 
    we can use the matrix to construct the adj
    or we can use the matrix itself

void dfs(int node, vector<vector<int>> &mat, vector<int> &vis) {
    vis[node] = 1;
    int n = mat.size();

    for(int nei=0; nei<n; nei++) {
        if(mat[node][nei] == 1 && !vis[nei])
            dfs(nei, mat, vis);
    }
}

int numComponents(vector<vector<int>> &mat) {
    int n = mat.size();
    vector<int> vis(n, 0);

    int components = 0;
    for(int i=0; i<n; i++) {
        if(!vis[i]) {
            dfs(i, mat, vis);
            components++;
        }            
    }
    return components;
}

============================================
session 3
============================================

============================================
prob 1
============================================
Longest Increasing Subsequence

approach
    recurrence
        we have a pick and skip approach
            once we pick, this is a part of the state for the next choice

    f(idx, prev)
        pick = 0
        pick if nums[idx] > prev
        skip = 
        return max(pick, skip)

*/
#include <vector>
#include <queue>
#include <assert.h>
using namespace std;

// 2^n time, n stack space
int f(int idx, int prev, vector<int> &nums) {
    if(idx == nums.size())
        return 0;

    int pick = 0;
    if(prev == -1 || nums[idx] > nums[prev]) 
        pick = 1 + f(idx+1, idx, nums);

    int skip = f(idx+1, prev, nums);

    return max(pick, skip);
}

int LIS1(vector<int> &nums) {
    return f(0, -1, nums);
}


// n^2 states
// n^2 time, n^2 space, n stack space
int memo(int idx, int prev, vector<int> &nums, vector<vector<int>> &dp) {
    if(idx == nums.size())
        return 0;

    if(dp[idx][prev] != -1)
        return dp[idx][prev];

    int pick = 0;
    if(prev == 0 || nums[idx] > nums[prev-1]) 
        pick = 1 + memo(idx+1, idx+1, nums, dp);

    int skip = memo(idx+1, prev, nums, dp);

    return max(pick, skip);
}

// range for idx 0..n-1, range for prev is -1.n-2
// right shift prev by 1
int LIS2(vector<int> &nums) {

    int n = nums.size();
    vector<vector<int>> dp(n, vector<int>(n, -1));
    return memo(0, 0, nums, dp);
}

/*
for tabulation we can take a different approach
instead of tabulating the idx, prev approach for suffix dp
we use prefix dp

it collapses to 1dp 

f(i)
    LIS ending at i

    for i 0 ..n-1
        for j=0 j<i
            if nums[j] > nums[i]
                dp[i] = max(dp[i], 1 + dp[j])

*/

// O(n^2 time), O(n) space
int LIS3(vector<int> &nums) {

    int n = nums.size();
    vector<int> dp(n, 1);

    int ans = 1;
    for(int i=1; i<n; i++) {
        for(int j=0; j<i; j++) {
            if(nums[i] > nums[j]) {
                dp[i] = max(dp[i], 1 + dp[j]);
                ans = max(ans, dp[i]);
            }                
        }
    }
    return ans;
}

// O(n^logn time), O(n) space
int LIS4(vector<int> &nums) {

    int n = nums.size();
    vector<int> tails;
    tails.push_back(nums[0]);

    int ans = 1;
    for(int i=1; i<n; i++) {
        if(nums[i] > tails.back()) {
            tails.push_back(nums[i]);
        }
        else {
            auto it = lower_bound(tails.begin(), tails.end(), nums[i]);
            *it = nums[i];
        }
    }
    return tails.size();
}


int main() {
    
    vector<int> nums;
    nums = {10,9,2,5,3,7,101,18};
    auto x = LIS1(nums);
    assert(LIS1(nums) == 4);
    assert(LIS2(nums) == 4);
    assert(LIS3(nums) == 4);
    assert(LIS4(nums) == 4);


    nums = {0,1,0,3,2,3};
    assert(LIS1(nums) == 4);
    assert(LIS2(nums) == 4);
    assert(LIS3(nums) == 4);
    assert(LIS4(nums) == 4);

    return 0;
}
