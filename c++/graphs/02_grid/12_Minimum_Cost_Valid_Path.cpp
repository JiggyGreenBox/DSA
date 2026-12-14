/*
Minimum Cost to Make at Least One Valid Path in a Grid
    [https://leetcode.com/problems/minimum-cost-to-make-at-least-one-valid-path-in-a-grid/description/]

Given an m x n grid. Each cell of the grid has a sign pointing to the 
next cell you should visit if you are currently in this cell. The 
sign of grid[i][j] can be:

1 which means go to the cell to the right. (i.e go from grid[i][j] to 
grid[i][j + 1])
2 which means go to the cell to the left. (i.e go from grid[i][j] to 
grid[i][j - 1])
3 which means go to the lower cell. (i.e go from grid[i][j] to grid[i 
+ 1][j])
4 which means go to the upper cell. (i.e go from grid[i][j] to grid[i 
- 1][j])
Notice that there could be some signs on the cells of the grid that 
point outside the grid.

You will initially start at the upper left cell (0, 0). A valid path 
in the grid is a path that starts from the upper left cell (0, 0) and 
ends at the bottom-right cell (m - 1, n - 1) following the signs on 
the grid. The valid path does not have to be the shortest.

You can modify the sign on a cell with cost = 1. You can modify the 
sign on a cell one time only.

Return the minimum cost to make the grid have at least one valid path.



vector<vector<int>> grid = {{1, 1, 1, 1}, {2, 2, 2, 2}, {1, 1, 1, 1}, {2, 2, 2, 2}};

Output: 3
Explanation: You will start at point (0, 0).
The path to (3, 3) is as follows. (0, 0) --> (0, 1) --> (0, 2) --> 
(0, 3) change the arrow to down with cost = 1 --> (1, 3) --> (1, 2) 
--> (1, 1) --> (1, 0) change the arrow to down with cost = 1 --> (2, 
0) --> (2, 1) --> (2, 2) --> (2, 3) change the arrow to down with 
cost = 1 --> (3, 3)
The total cost = 3.


vector<vector<int>> grid = {{1, 1, 3}, {3, 2, 2}, {1, 1, 4}};
0
*/


/*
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
*/
#include <vector>
#include <climits>
#include <deque>
#include <assert.h>
using namespace std;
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

int main() {

    vector<vector<int>> grid;
    grid = {
        {1, 1, 3},
        {3, 2, 2},
        {1, 1, 4}
    };
    // Output: 0
    // auto x = minCost(grid);
    assert(minCost(grid) == 0);

    grid = {
        {1, 2},
        {4, 3}
    };
    // Output: 1
    
    assert(minCost(grid) == 1);

    return 0;
}
/*
For 0-1 BFS, the standard complexity is:
    O(V+E)

For an r x c grid:
- V = rc
- E <= 4rc
Therefore:
Resource	Complexity
Time	O(rc)
Distance array	O(rc)
Deque	O(rc)
Total auxiliary space	O(rc)
*/