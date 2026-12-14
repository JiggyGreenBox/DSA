/*
============================================
dec 12
    last dec 10
============================================
dp and graph focus
============================================


============================================
Problem 2
============================================

LeetCode 416 — Partition Equal Subset Sum

You are given an integer array nums.

Return true if you can partition the array into two subsets such that 
the sum of elements in both subsets is equal. Otherwise, return false.

Each element must belong to exactly one subset.


approach
    we want 2 sums of the subsets such that
    s1 == s2

    s1 + s2 = total
    we want total - 2s == 0, since we want s1 == s2

    we want s == total/2

    we can have a pick and skip approach
        at each idx we either pick or skip
        we carry a target sum

    at i==n
        return sum == 0

code:
---
// 2 choices for each n
// 2^n time
// n stack space 1 extra space
bool dfs(int idx, int sum, vector<int> &nums) {
    int n = nums.size();
    if(idx == n)
        return sum == 0;

    bool pick = false;
    if(nums[idx] <= sum)
        pick = dfs(idx+1, sum - nums[idx], nums);
    bool skip = dfs(idx+1, sum, nums);

    return pick || skip;
}

bool partition(vector<int> &nums) {
    int total = accumulate(nums.begin(), nums.end(), 0);
    if(total & 1)
        return false;    
    return dfs(0, total/2, nums);
}

// total states are 2*n
// 2*n time,
// n stack space
// dp array n*target
int memo(int idx, int sum, vector<int> &nums, vector<vector<int>> &dp) {
    int n = nums.size();
    if(idx == n)
        return sum == 0;

    if(dp[idx][sum] != -1)
        return dp[idx][sum];

    int pick = 0;
    if(nums[idx] <= sum)
        pick = memo(idx+1, sum - nums[idx], nums, dp);
    int skip = memo(idx+1, sum, nums, dp);

    return dp[idx][sum] = pick || skip;
}

memo states
    idx 0..n-1
    target 0..target

bool partition2(vector<int> &nums) {
    int total = accumulate(nums.begin(), nums.end(), 0);
    if(total & 1)
        return false;  
    int target = total/2;
    vector<vector<int>> dp(nums.size(), vector<int>(target+1, -1));
    return memo(0, total/2, nums, dp);
}

tabulation

    dp[i][s] = 
        pick = dp[i+1][s-num]
        skip = dp[i+1][s]

    we need next row
        so start from n-1 to 0
        we need s-num
            start from target to zero        


time
    n*k states
    n*k space
    1 stack space

bool partition3(vector<int> &nums) {
    int total = accumulate(nums.begin(), nums.end(), 0);
    if(total & 1)
        return false;
    int target = total/2;
    int n = nums.size();
    vector<vector<bool>> dp(n+1, vector<bool>(target+1, false));

    dp[n][0] = true;
    
    for(int i=n-1; i>=0; i--) {
        for(int t=target; t>=1; t--) {

            bool pick = false;
            if(nums[i] <= t)
                pick = dp[i+1][t-nums[i]];
            
            bool skip = dp[i+1][t];
            dp[i][t] = pick || skip;            
        }
    }
    return dp[0][target];
}
    // time
    // n*k states
    // k space
    // 1 stack space
bool partition4(vector<int> &nums) {
    int total = accumulate(nums.begin(), nums.end(), 0);
    if(total & 1)
        return false;
    int target = total/2;
    int n = nums.size();
    
    vector<bool> dp(target+1, false);
    dp[0] = true;
    
    for(int i=n-1; i>=0; i--) {
        // for(int t=nums[i]; t<=target; t++) { // we want s-num to be old
        for(int t=target; t>=nums[i]; t--) { // we want s-num to be old

            
            bool pick = dp[t-nums[i]];
            
            bool skip = dp[t];
            dp[t] = pick || skip;            
        }
    }
    return dp[target];
}


int main() {
    vector<int> nums = {1, 5, 11, 5};
    auto x = partition(nums);
    x = partition2(nums);
    assert(partition(nums) == true);
    assert(partition2(nums) == true);
    assert(partition3(nums) == true);
    assert(partition4(nums) == true);

    nums = {1, 2, 3, 5};
    assert(partition(nums) == false);
    assert(partition2(nums) == false);
    assert(partition3(nums) == false);
    assert(partition4(nums) == false);


    return 0;
}


============================================
Problem 3
============================================

cheapest flight with k stops

approach
    we want best dist from src to dst with k stops allowed

    k=2, flights = 3 = k+1
    dist[dst][4] = 800
    dist[dst][3] = 200
    dist[dst][0] = 1000
    our answer is 200

    stops of flights is part of the state

    dp[node][max_flights] = cost
        we want min of dp[dst][k+1]

    how do we prune
        we sort by cost
            then we only further travel the graph we get a better dist at that num of flights

*/
#include <vector>
#include <numeric>
#include <queue>
#include <climits>
#include <assert.h>
using namespace std;

/*
time
    adj O(V+E)
    pq (V+E) log(V)

state space
    V*k
transitions
    E*K 

    pq time
        O(EK*log(EK))

dist table
    O(VK)

pq space
    O(EK)
    
    
*/
int cheapest1(int n, vector<vector<int>> flights, int k, int src, int dst) {

    // 1. construct adj
    vector<vector<pair<int, int>>> adj(n);
    for(auto &f : flights) {
        adj[f[0]].push_back({f[1], f[2]});
    }

    // 2. queue, vis
    vector<vector<int>> vis(n, vector<int>(k+2, INT_MAX));
    vis[src][k+1] = 0;

    
    using T = tuple<int,int, int>; // cost, node, flights_rem
    priority_queue<T, vector<T>, greater<T>> pq;
    pq.push({0, src, k+1});

    while(!pq.empty()) {
        auto [cost, node, flights_rem] = pq.top();
        pq.pop();

        if(node == dst) 
            return cost; // pq would give us the cheapest cost to reach dst, first
        
        if(flights_rem == 0)
            continue;

        for(auto &[nei, price] : adj[node]) {
            int newCost = cost + price;

            

            if(newCost < vis[nei][flights_rem-1]) {
                vis[nei][flights_rem-1] = newCost;
                pq.push({newCost, nei, flights_rem-1});
            }
        }
    }
    return -1; // dst wasnt reachable
}

/*
approach 2
    we have k+1 flights allowed atmost

    try take k+1 flights to find the best distance to src

    we store dist[nodes]

    each iteration is 1 flight
        we use 2 dist arrays to make sure we dont pollute date with iterations
        dist[1,2,4,INT_MAX]
            last was unreachable in the limit

    
    dry run
        {0, 1, 100},
        {1, 2, 100},
        {2, 3, 100},
        {0, 2, 500}

    prev = [0, INF, INF, INF]
    next = [0, INF, INF, INF]

    for 0,1, 100
        next[1] = min(next[1], prev[0] + 100) = 100

    prev = [0, INF, INF, INF]
    next = [0, 100, INF, INF]

    for 1,2, 100
        if prev[1] == INF?
            yes because flight 1 was not reached in the prev flight

            thats why we keep DS separate
                they separate reachablilit by flights

    

*/


int cheapest2(int n, vector<vector<int>> flights, int k, int src, int dst) {

    // 1. construct dist
    vector<int> prev(n, INT_MAX);
    prev[src] = 0;

    vector<int> next;

    // allow k+1 flights
    for(int i=0; i<=k; i++) {
        next = prev;

        for(auto &f : flights) {
            int u = f[0];
            int v = f[1];
            int wt = f[2];

            // was u reachable last flight
            // then take the next flight
            if(prev[u] != INT_MAX)
                next[v] = min(next[v], prev[u] + wt);
        }
        prev = next;
    }
    

    return prev[dst] == INT_MAX ? -1 : prev[dst]; // dst wasnt reachable
}

int main() {    
    int n = 4;
    vector<vector<int>> flights = {
        {0, 1, 100},
        {1, 2, 100},
        {2, 3, 100},
        {0, 2, 500}
    };
    int src = 0;
    int dst = 3;
    int k = 1;

    auto x = cheapest2(n, flights, k, src, dst);

    assert(cheapest1(n, flights, k, src, dst) == 600); // 500 + 100 = 600


    n = 4;
    flights = {
        {0, 1, 100},
        {1, 2, 100},
        {2, 3, 100},
        {0, 2, 500}
    };
    src = 0;
    dst = 3;
    k = 2;

    assert(cheapest1(n, flights, k, src, dst) == 300); // 100 + 100 + 100 = 300

    return 0;
}
