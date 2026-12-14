/*
2054. Two Best Non-Overlapping Events
    [https://leetcode.com/problems/two-best-non-overlapping-events/description/]

You are given a 0-indexed 2D integer array of events where events[i] 
= [startTimei, endTimei, valuei]. The ith event starts at startTimei 
and ends at endTimei, and if you attend this event, you will receive 
a value of valuei. You can choose at most two non-overlapping events 
to attend such that the sum of their values is maximized.

Return this maximum sum.

Note that the start time and end time is inclusive: that is, you 
cannot attend two events where one of them starts and the other ends 
at the same time. More specifically, if you attend an event with end 
time t, the next event must start at or after t + 1.


Input: events = [[1,3,2],[4,5,2],[2,4,3]]
Output: 4
Explanation: Choose the green events, 0 and 1 for a sum of 2 + 2 = 4.

Input: events = [[1,3,2],[4,5,2],[1,5,5]]
Output: 5
Explanation: Choose event 2 for a sum of 5.

Input: events = [[1,5,3],[1,5,1],[6,6,5]]
Output: 8
Explanation: Choose events 0 and 2 for a sum of 3 + 5 = 8.
*/


/*
each event is 
struct Event {
    int start;
    int end;
    int value;
}

each event
    attend
    skip

once event is attended
    the next has to be strictly greater than current end time

dp[i][k]
    k is remaining events
    i is current index

transition
    dp[i][k]
        pick
            attend so reduce k by 1
            find next valid index
            pick = value + dp[next][k-1]
        skip            
            dp[i+1][k]

        return max(pick, skip)

base cases
    dp[*][0] = 0
    dp[n][k] = 0
*/

#include <algorithm>
#include <vector>
#include <assert.h>
#include <tuple>
using namespace std;

/*
leetcode input
    vector<vector<int>> events = {{1, 3, 2}, {4, 5, 2}, {2, 4, 3}};
*/
// int maxTwoEvents(vector<vector<int>>& events) {}

int dfs(int idx, int k, vector<tuple<int,int,int>> &events) {
    int n = events.size();

    if(idx == n)
        return 0;

    if(k==0)
        return 0;

    // pick
    int curr_value = std::get<2>(events[idx]);
    int curr_end = std::get<1>(events[idx]);

    // auto it = std::upper_bound(events.begin() + idx, events.end(), std::make_tuple(curr_end, 0, 0));
    auto it = upper_bound(
        events.begin() + idx,
        events.end(),
        curr_end,
        [](int end, const tuple<int,int,int>& event) {
            return end < get<0>(event);
        }
    );

    int next_idx = it - events.begin(); 
    
    int pick = curr_value + dfs(next_idx, k-1, events);

    int skip = dfs(idx+1, k, events);

    return max(pick, skip);
}

int maxEvents(
    vector<int> &startTime,
    vector<int> &endTime,
    vector<int> &value
) {
    vector<tuple<int,int,int>> events;
    int n = value.size();
    for(int i=0; i<n; i++) {
        events.push_back({startTime[i], endTime[i], value[i]});
    }

    sort(events.begin(), events.end());

    return dfs(0, 2, events);
}

/*
memoization
    idx range [0..n-1]
        and dp[n] = 0

    k range 0..k
        dp[*][0] = 0
*/
int memo(int idx, int k, vector<tuple<int,int,int>> &events, vector<vector<int>> &dp) {
    int n = events.size();

    if(idx == n)
        return 0;

    if(k==0)
        return 0;

    if(dp[idx][k] != -1)
        return dp[idx][k];

    // pick
    int curr_value = std::get<2>(events[idx]);
    int curr_end = std::get<1>(events[idx]);
    
    auto it = upper_bound(
        events.begin() + idx,
        events.end(),
        curr_end,
        [](int end, const tuple<int,int,int>& event) {
            return end < get<0>(event);
        }
    );

    int next_idx = it - events.begin(); 
    
    int pick = curr_value + memo(next_idx, k-1, events, dp);

    int skip = memo(idx+1, k, events, dp);

    return dp[idx][k] = max(pick, skip);
}

int maxEvents2(
    vector<int> &startTime,
    vector<int> &endTime,
    vector<int> &value
) {
    vector<tuple<int,int,int>> events;
    int n = value.size();
    for(int i=0; i<n; i++) {
        events.push_back({startTime[i], endTime[i], value[i]});
    }

    sort(events.begin(), events.end());


    vector<vector<int>> dp(n+1, vector<int>(2+1, -1));

    return memo(0, 2, events, dp);
}

int main() {

    vector<int> startTime = {1, 2, 3, 4};
    vector<int> endTime   = {2, 3, 4, 5};
    vector<int> value     = {10, 20, 30, 40};

    auto x = maxEvents(startTime, endTime, value);
    assert(maxEvents(startTime, endTime, value) == 60);
    assert(maxEvents2(startTime, endTime, value) == 60);

    startTime = {1, 2, 3};
    endTime   = {3, 4, 5};
    value     = {50, 10, 40};
    x = maxEvents(startTime, endTime, value);
    assert(maxEvents(startTime, endTime, value) == 50);
    assert(maxEvents2(startTime, endTime, value) == 50);


    return 0;
}