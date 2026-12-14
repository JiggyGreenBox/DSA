#include <string>
#include <algorithm>
#include <vector>
#include <queue>
#include <assert.h>
using namespace std;

/*
f(node, mask)
    use bit mask to store if nodes are visited
    set bit in mask
        mask |= (1 << node)

    if all are set
        mask == (1<<n) - 1

we use BFS so that from each starting node
    we try options to see where we can visit all nodes
        earliest to visit all will have the shortest path / dist

Let V=n and E be the number of edges.
- Number of states: V * 2^V
- Time: O(2^V (V+E))
- Space: O(V * 2^V)
*/

int shortestVisitAll(int n, vector<vector<int>> &adj) {
    int mask = 0;
    queue<pair<int,int>> q; // node, mask
    vector<vector<bool>> vis(n, vector<bool>((1<<n), false));

    // enqueue all nodes as the starting nodes
    for(int i=0; i<n; i++) {
        int new_mask = mask | (1<<i);
        q.push({i, new_mask});
        vis[i][new_mask] = true;
    }

    int steps = 0;
    while(!q.empty()) {
        int sz = q.size();
        while(sz--) {

            auto [node, mask] = q.front();
            q.pop();

            // all nodes visited
            if(mask == (1<<n)-1)
                return steps;

            for(int nei : adj[node]) {
                int new_mask = mask | (1<<nei);

                if(!vis[nei][new_mask]) {
                    q.push({nei, new_mask});
                    vis[nei][new_mask] = true;
                }
            }            
        }
        steps++;
    }
    return -1;
}


int main() {
    vector<vector<int>> adj = {{1,2,3}, {0},{0},{0}};
    auto x = shortestVisitAll(adj.size(), adj);

    return 0;
}