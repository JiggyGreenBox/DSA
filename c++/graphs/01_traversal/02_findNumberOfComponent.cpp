#include <iostream>
#include <vector>
#include <assert.h>
#include <queue>
using namespace std;



// [[0, 1], [1, 2], [2, 3], [4, 5]]

// 0 
//     1
//         2
//             3
// 4
//     5

// 6

// [0] = [1]
// [1] = [0,2]
// [2] = [1,3]
// [3] = [2]
// [4] = [5]
// [5] = [4]
// [6] = []

// for 0..V
//     bfs()
//         q
//         q.push
//         visited
//             while q.empty

//         components++



int findNumberOfComponent(int V, vector<vector<int>> &edges) {
    vector<int> adj[V];
    vector<int> visited(V, 0);

    for(auto edge : edges) {
        adj[edge[0]].push_back(edge[1]);
        adj[edge[1]].push_back(edge[0]);
    }

    int components = 0;

    for(int i=0; i<V; i++) {
        // bfs
        if(!visited[i]) {
            queue<int> q;
            q.push(i);
            visited[i] = 1;

            while(!q.empty()) {
                int node = q.front();
                q.pop();

                for(auto child : adj[node]) {
                    if(!visited[child]) {
                        visited[child] = 1;
                        q.push(child);
                    }
                }
            }
            
            components++;            
        }
    }
    return components;
}

void dfs(int node, vector<vector<int>> &adj, vector<int> &vis) {
    vis[node] = 1;

    for(int nei : adj[node]) {
        if(!vis[nei])
            dfs(nei, adj, vis);
    }
}

int f_dfs(int V, vector<vector<int>> &edges) {
    vector<vector<int>> adj(V);

    for(auto &e : edges) {
        adj[e[0]].push_back(e[1]);
        adj[e[1]].push_back(e[0]);
    }

    vector<int> vis(V, 0);
    int count = 0;
    for(int i=0; i<V; i++) {
        if(!vis[i]) {
            dfs(i, adj, vis);
            count++;
        }
    }
    return count;
}

int main() {

    int V = 7;
    vector<vector<int>> edges = {{0, 1}, {1, 2}, {2, 3}, {4, 5}};

    cout << findNumberOfComponent(V, edges) << endl; // 3
    assert(findNumberOfComponent(V, edges) == 3);
    assert(f_dfs(V, edges) == 3);

    V = 4;
    edges = {{0,1}, {1,2}};
    cout << findNumberOfComponent(V, edges) << endl; // 2
    assert(findNumberOfComponent(V, edges) == 2);
    assert(f_dfs(V, edges) == 2);

    return 0;
}

// DFS/BFS = O(V + E)
// space O(V)