/*
============================================
dec 13
    last dec 12
============================================
dp and graph focus
============================================

Problem 4 — Minimum Cost to Make at Least One Valid Path in a Grid

approach

    The objective is not to minimize the number of moves. It's to 
    minimize the number of direction changes.

    so either we move in the original direction with 0 changes
    or we move in another direction with 1 change

    when we reach the dst we want the minimum changes

    choices are 0-1


    Value	Direction
    1	Right
    2	Left
    3	Down
    4	Up

    1  x+1,y
    2  y-1,y
    3  x,y+1
    4  x,y-1

    vector<pair<int,int>> dirs = {{},{}}

    for i=1; i<dirs.size; i++
        cost = 0
        if grid[r][c] == i
            cost = 1

        nx,nc = ...
        
time complexity
    nm*4
        every cell is pushed into the deque

    space
        n*m dist

code:
int minCost(vector<vector<int>> &grid) {

    if(grid.empty() || grid[0].empty()) {
        return 0;
    }
    int r = grid.size();
    int c = grid[0].size();

    // 1:right, 2:left, 3:down, 4:up, offset +1
    vector<pair<int,int>> dirs = {{0,1},{0,-1},{1,0},{-1,0}};

    vector<vector<int>> dist(r, vector<int>(c, INT_MAX));
    dist[0][0] = 0;

    using T = tuple<int,int,int>; // cost, row, col
    deque<T> dq;
    dq.push_front({0, 0, 0});

    while(!dq.empty()) {

        auto [currCost, x, y] = dq.front();
        dq.pop_front();

        // prune stale entries
        if(currCost != dist[x][y])
            continue;

        if(x == r-1 && y == c-1) 
            return currCost;

        // direction and cost must be linked
        for(int direction=1; direction<=4; direction++) {
            int cost = (grid[x][y] == direction) ? 0 : 1;

            auto &[dx,dy] = dirs[direction-1];
            
            int nx = x + dx;
            int ny = y + dy;

            if(nx < 0 || nx >= r || ny < 0 || ny >= c)
                continue;

            int newCost = cost + dist[x][y];
            if(newCost < dist[nx][ny]) {

                dist[nx][ny] = newCost;

                if(cost == 0) {
                    dq.push_front({newCost, nx, ny});
                }
                else {
                    dq.push_back({newCost, nx, ny});
                }
            }            
        }
    }

    return -1; // unreachable
}
============================================
Problem 5 — Course Schedule
============================================

approach
    courses are given in a manner
        where course A must be completed before course B
        A->B

    if we topolically order these courses
    if the topological ordered nodes include all nodes, then there are no cycle
    and the courses can be taken

    time
        build adj
            O(V+E)
        indegree
            O(V+E)
        
        queue
            O(V+E)

    space
        adj
            O(V+E)
        indegree
            O(V)

        queue
            V
*/
#include <vector>
#include <climits>
#include <deque>
#include <queue>
#include <assert.h>
using namespace std;

bool isPossible(int n, vector<vector<int>> &courses) {
    vector<vector<int>> adj(n);
    for(auto &c : courses) {
        adj[c[1]].push_back(c[0]);
    }

    vector<int> indegree(n);
    for(int i=0; i<n; i++) {
        for(int nei : adj[i]) {
            indegree[nei]++;
        }
    }

    
    queue<int> q;
    for(int i=0; i<n; i++) {
        if(indegree[i] == 0)
            q.push(i);
    }

    int processed = 0;
    while(!q.empty()) {
        int node = q.front();
        q.pop();

        processed++;

        for(int nei : adj[node]) {
            indegree[nei]--;
            if(indegree[nei] == 0)
                q.push(nei);
        }
    }

    return processed == n;
}

int main() {

    int numCourses = 2;
    vector<vector<int>> prerequisites = {
        {1, 0}
    };

    auto x = isPossible(numCourses, prerequisites);

    numCourses = 2;
    prerequisites = {
        {1, 0},
        {0, 1}
    };
    x = isPossible(numCourses, prerequisites);


    return 0;
}
