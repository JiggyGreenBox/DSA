/*
============================================
dec 1
    last nov 30
============================================
Problem 1
============================================
Problem 1 of 3 — Medium
Course Schedule II — LeetCode 210

You are given numCourses courses labelled from 0 to numCourses - 1, 
and an array prerequisites where prerequisites[i] = [a, b] means you 
must take course b before course a.

numCourses = 3;
prerequisites = {
    {1, 0},
    {2, 1}
};
{0, 1, 2}


we can use toposort to get the ordering of the dependencies
using an indegree vector
then process neighbours

if the topo vector size isnt the same as the input size
then theres a circular dependency somewhere

time 
    O(V+E) adj

    O(V+E) queue

space
    O(V) indegree
    O(V) topo
    queue O(V)

code
    vector<int> courseSchedule2(vector<vector<int>> &courses, int n) {

        if(n == 0)
            return {};

        vector<int> indegree(n, 0);
        vector<vector<int>> adj(n);
        for(auto &c : courses) {
            adj[c[1]].push_back(c[0]);
            indegree[c[0]]++;
        }

        queue<int> q;

        for(int i=0; i<n; i++) {
            if(indegree[i] == 0) {
                q.push(i);
            }
        }

        vector<int> topo;

        while(!q.empty()) {
            int course = q.front();
            q.pop();

            topo.push_back(course);

            for(int nei : adj[course]) {
                indegree[nei]--;
                if(indegree[nei] == 0)
                    q.push(nei);
            }
        }

        if(topo.size() != n)
            return {};

        return topo;
    }    


follow-up
    A few things I'd expect an interviewer to explore:
    - Can you return a valid ordering if multiple courses have indegree zero?
    - Can you solve this using DFS instead of BFS?
    - How would you return an actual cycle, rather than just detect that one exists?
    - What happens if duplicate prerequisite pairs are allowed?

    if many have indegree of 0
        yes valid ordering is still possible
    i dont know about dfs/bfs, we will need to track visited i think, to prevent cycles
    i dont know how to return the cycle
    duplicate pairs, will still be processed by toposort


============================================
Problem 2
============================================
Minimum Window Substring — LeetCode 76

Given two strings s and t, return the minimum window substring of s 
such that every character in t (including duplicates) is included in 
the window.

If no such substring exists, return an empty string.


s = "ADOBECODEBANC";
t = "ABC";

// Output: "BANC"


approach
    brute force
        we generate each substring (n^2)
            and check using a DS if target is there
                if yes, track len, return min

    we can use a sliding window approach
        we can expand till our condition is met
            when met, update min-len
        shrink window


    we need to find count of chars from the target (t)
    we also need len of chars from target(t)


    time O(n)
    space O(n)

code
    string minsubstring(string &s, string &t) {
        
        vector<int> count(256, 0);

        for(char c : t)        
            count[static_cast<unsigned char>(c)]++; // count[c-'a']++;

        int left = 0;
        int remaining = t.size();
        int min_len = INT_MAX;
        int start = 0;

        for(int right=0; right<s.size(); right++) {

            // int c = s[right] - 'a';
            int c = static_cast<unsigned char>(s[right]);

            // found a char from t
            if(count[c] > 0)    
                remaining--;
            
            count[c]--;

            // all chars found
            while(remaining == 0) {
                // min_len = min(min_len, right-left+1);
                if(min_len > right-left+1) {
                    min_len = right-left+1;
                    start = left;
                }

                int c = static_cast<unsigned char>(s[left]);
                count[c]++;
                if(count[c] > 0)
                    remaining++;

                left++;
            }
        }

        return min_len == INT_MAX ? "" : s.substr(start, min_len);
    }

============================================
Problem 3
============================================
Largest Rectangle in Histogram — LeetCode 84

heights = {2, 1, 5, 6, 2, 3};

// Output: 10


to calculate the span of a bar of the histogram
we need the prev smaller, and next smaller
then this is the span
the rect area is span*height
we track max


time 3n
space n


code
    int largestRect(vector<int> &heights) {
        int n = heights.size();
        if(n == 0)
            return 0;

        int max_area = 0;

        vector<int> pse(n, -1);
        stack<int> st;
        for(int i=0; i<n; i++) {
            while(!st.empty() && heights[i] <= heights[st.top()]) {
                st.pop();
            }

            if(!st.empty())
                pse[i] = st.top();

            st.push(i);
        }

        st = {};
        vector<int> nse(n, n);
        for(int i=n-1; i>=0; i--) {
            while(!st.empty() && heights[i] <= heights[st.top()]) {
                st.pop();
            }

            if(!st.empty())
                nse[i] = st.top();

            st.push(i);
        }


        for(int i=0; i<n; i++) {
            int len = (i - pse[i]) + (nse[i]-i) - 1;
            int area = heights[i] * len;
            max_area = max(max_area, area);
        }
        return max_area;
    }

    int largestRect2(vector<int> &heights) {
        int n = heights.size();
        if(n == 0)
            return 0;

        int max_area = 0;
        
        stack<int> st;
        for(int i=0; i<n; i++) {
            int curr_height = (i==n) ? 0 : heights[i];
            while(!st.empty() && curr_height <= heights[st.top()]) {
                int mid = st.top();
                st.pop();
                int left = st.empty() ? -1 : st.top();

                int len = i-left-1;
                max_area = max(max_area, heights[mid] * len);
            }        

            st.push(i);
        }

        // while(!st.empty()) {
        //     int mid = st.top();
        //     st.pop();
        //     int left = st.empty() ? -1 : st.top();

        //     int len = n-left-1;
        //     max_area = max(max_area, heights[mid] * len);
        // }
        return max_area;
    }


============================================
Problem 4
============================================
You are given an array of integers nums and an integer k.

Return the k most frequent elements. You may return the answer in any 
order.

Example 1
nums = {1, 1, 1, 2, 2, 3};
k = 2;

// Output: {1, 2}


Example 2
nums = {1};
k = 1;

// Output: {1}


    Constraints
    - 1 <= nums.length <= 100000
    - -10000 <= nums[i] <= 10000
    - k is in the range [1, number of unique elements].
    - The answer is guaranteed to be unique.


approach
    use a unordered_map to count freq

    for each freq insert into min-heap of size k

    return nums from min-heap

    O(n) time for freq
    O(nlogk) time for min-heap
    O(k) time to return elements
    O(klogk) reverse

    total:O(nlogk) time
    O(n + k) space

code
    vector<int> topKFreq(vector<int> &nums, int k) {
        unordered_map<int,int> freq;
        for(int num : nums) 
            freq[num]++;

        using P = pair<int,int>;
        priority_queue<P, vector<P>, greater<P>> pq;

        for(auto [num, count] : freq) {

            pq.push({count, num});

            if(pq.size() > k)
                pq.pop();
        }

        vector<int> ans;
        while(!pq.empty()) {
            ans.push_back(pq.top().second);
            pq.pop();
        }
        reverse(ans.begin(), ans.end());
        return ans;
    }

    vector<int> topKFreqBucket(vector<int> &nums, int k) {

        int n = nums.size();

        unordered_map<int, int> freq;

        for(int num : nums)
            freq[num]++;

        vector<vector<int>> buckets(n + 1);

        for(auto &[num, count] : freq)
            buckets[count].push_back(num);

        vector<int> ans;

        for(int i = n; i >= 1; i--) {
            for(int num : buckets[i]) {
                ans.push_back(num);

                if(ans.size() == k)
                    return ans;
            }
        }

        return ans;
    }

    vector<int> topKbuc(vector<int> &nums, int k) {
        int n = nums.size();
        unordered_map<int,int> freq;
        for(int num : nums)
            freq[num]++;

        vector<vector<int>> buckets(n+1);

        for(auto &[num, count] : freq) {
            buckets[count].push_back(num);
        }

        vector<int> ans;
        for(int i=n; i>=1; i--) {
            for(int num : buckets[i]) {
                ans.push_back(num);

                if(ans.size() == k)
                    return ans;
            }
        }
        return ans;
    }

    int main() {    
        vector<int> nums = {1, 1, 1, 2, 2, 3};
        int k = 2;
        auto x = topKFreq(nums, k);
        x = topKFreqBucket(nums, k);
        x = topKbuc(nums, k);
        return 0;
    }

============================================
Problem 5
============================================
Number of Islands — LeetCode 200

    we use a bfs approach
        when we exit bfs an island is traversed
    return total islands

    time 
        m * n
            every cell visited once
    space
        m * n for vis
        m*n queue worst case
*/
#include <vector>
#include <algorithm>
#include <unordered_map>
#include <queue>
using namespace std;

int numIslands(vector<vector<char>> &grid) {

    if(grid.empty() || grid[0].empty())
        return 0;

    int n = grid.size();
    int m = grid[0].size();
    vector<vector<int>> vis(n, vector<int>(m, 0)); // we can also use the grid itself

    int dx[] = {1,-1,0,0};
    int dy[] = {0,0,1,-1};

    int islands = 0;

    for(int i=0; i<n; i++) {
        for(int j=0; j<m; j++) {
            if(grid[i][j] == '1' && !vis[i][j]) {

                queue<pair<int,int>> q;
                q.push({i,j});

                vis[i][j] = 1;

                while(!q.empty()) {
                    auto [x, y] = q.front();
                    q.pop();

                    for(int k=0; k<4; k++) {
                        int nx = x + dx[k];
                        int ny = y + dy[k];

                        if(nx>=0 && nx<n && 
                            ny>=0 && ny<m &&
                            grid[nx][ny] == '1' &&
                            !vis[nx][ny]) 
                        {
                            vis[nx][ny] = 1;
                            q.push({nx, ny});                            
                        }
                    }
                }

                islands++;
            }
        }
    }
    return islands;
}

int main() {    
    vector<vector<char>> grid = {
        {'1','1','0','0','0'},
        {'1','1','0','0','0'},
        {'0','0','1','0','0'},
        {'0','0','0','1','1'}
    };
    int k = 2;
    auto x = numIslands(grid);    
    return 0;
}