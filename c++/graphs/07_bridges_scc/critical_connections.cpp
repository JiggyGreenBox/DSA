/*
Problem 10 — Critical Connections in a Network (LC 1192)

check this website
    https://neelmishra.github.io/blog/dsa/graphs/bridges-articulation-points/articulation-points.html


There are n servers numbered from 0 to n-1, connected by connections, 
where each connection is an undirected edge.

The network is initially connected.

A connection is called critical if removing it causes the network to 
become disconnected.

Return all critical connections in any order.

n = 4;

connections = {
    {0, 1},
    {1, 2},
    {2, 0},
    {1, 3}
};

// Output: {{1, 3}}

n = 2;

connections = {
    {0, 1}
};

// Output: {{0, 1}}


approach
    we are looking for an edge which on removal would split the graph into multiple components
    these edges are called bridges

    we can use an algorithm to find them
    brute force is remove the edge, perform dfs, if all nodes are reachable, not critical, restore edge

    a better algo is with 1 dfs and 2 vectors of discovered and lowest ancestor reachable
        when we encounter a back edge we update the lowest reachable ancestor

    when we complete the dfs we update the lowest ancestor for the entire chain
    if we find that a childs lowest ancestor is greater than the parents discovery, that edge is a critical edge

    time
        adj V+E
        dfs
            V+E
            every node is visited once
    space
        adj V+E
        disc V
        low V
        stack space
            V        
*/
#include <vector>
#include <string>
#include <unordered_map>
#include <unordered_set>
#include <algorithm>
#include <functional>
#include <numeric>
using namespace std;


vector<vector<int>> criticalConnections(int n, vector<vector<int>> &connections) {
    vector<vector<int>> adj(n);
    for(auto &c : connections) {
        adj[c[0]].push_back(c[1]);
        adj[c[1]].push_back(c[0]);
    }

    vector<int> disc(n, -1);
    vector<int> low(n, -1);
    int timer = 0;

    vector<vector<int>> criticalEdges;

    function<void(int,int)> dfs = [&](int node, int parent) {
        disc[node] = low[node] = timer++;

        for(int nei : adj[node]) {
            if(nei == parent)
                continue;

            // backedge
            if(disc[nei] != -1) {
                low[node] = min(low[node], disc[nei]);
            }
            else {
                dfs(nei, node);

                low[node] = min(low[node], low[nei]);

                if(low[nei] > disc[node]) {
                    criticalEdges.push_back({node, nei});
                }
            }
        }
    };

    for(int i=0; i<n; i++) {
        if(disc[i] == -1)
            dfs(i, -1);
    }
    
    return criticalEdges;
}


int main() {        

    int n = 4;
    vector<vector<int>> connections = {
        {0, 1},
        {1, 2},
        {2, 0},
        {1, 3}
    };

    auto x = criticalConnections(n, connections);

    n = 2;

    connections = {
        {0, 1}
    };
    x = criticalConnections(n, connections);

    return 0;
}
