/*
============================================
dec 24
    last dec 22
============================================
Problem 1
============================================

find bridges
    
approach 
    we need to find edges whose removal
    increases the components count in the graph

    brute force
        for each edge
            remove edge
            count components
            restore edge

    optimal
        we can use tarjans algo
            we need low, disc vectors for lowest ancestor, and discovered

        then using dfs, ignore parent, if we find a backedge, update lowest ancestor
        when we complete dfs update lowest ancestor

        if we find that a neighbours lowest ancestor is greater than discovery of node
        then theres another way to get to nei

        but if low[nei] > disc[node]
            this edge is the only way to reach nei
                its a bridge

    time
        O(V+E) adj
        dfs
            O(V+E)
    space
        O(V+E) adj
        O(V) disc
        O(V) low

        stack
            O(V)

code:
    vector<vector<int>> criticalEdges(int n, vector<vector<int>> &edges) {
        // 1. construct adj list
        vector<vector<int>> adj(n);
        for(auto &e : edges) {
            adj[e[0]].push_back(e[1]);
            adj[e[1]].push_back(e[0]);
        }

        // 2. lowest ancestor, discovered vectors
        int timer = 0;
        vector<int> disc(n, -1);
        vector<int> low(n, -1);
        vector<vector<int>> critical;

        function<void(int,int)> dfs = [&](int node, int parent) {
            disc[node] = low[node] = timer++;

            for(int nei : adj[node]) {
                if(nei == parent)
                    continue;

                // unvisited node
                if(disc[nei] == -1) {
                    dfs(nei, node);

                    low[node] = min(low[node], low[nei]);

                    // this edge is the only way to nei
                    if(low[nei] > disc[node]) {
                        critical.push_back({node, nei});
                    }
                }
                // back edge
                else {
                    // update lowest ancestor
                    low[node] = min(low[node], disc[nei]);
                }
            }
        };

        for(int i=0; i<n; i++) {
            if(disc[i] == -1)
                dfs(i, -1);
        }
        return critical;
    }

============================================
Problem 2
============================================

critical nodes:
    find nodes whose removal splits the graph into multiple components

    brute
        remove node from adj list
            then count components
        restore node

    we use the tarjan algo to find critical nodes
    we use dfs and have 2 vectors lowest ancestor and discovered
    as we traverse, we insert discovery time into vector, and if we find a backedge we update lowest ancestor
    if we can reach cant reach an earlier or same node from the child the node is considered to be critical
    and in the case of the root node, no parent exists, so we need to track children
    if more than 2 children then the node is critical
    
*/
#include <vector>
#include <functional>
using namespace std;

vector<int> criticalNodes(int n, vector<vector<int>> &edges) {
    // 1. adj
    vector<vector<int>> adj(n);
    for(auto &e : edges) {
        adj[e[0]].push_back(e[1]);
        adj[e[1]].push_back(e[0]);
    }

    // 2. DSs
    int timer = 0;
    vector<int> disc(n, -1);
    vector<int> low(n, -1);
    vector<bool> isAP(n, false);


    function<void(int,int)> dfs = [&](int node, int parent) {
        disc[node] = low[node] = timer++;
        int children = 0;

        for(int nei : adj[node]) {
            if(nei == parent)
                continue;

            if(disc[nei] == -1) {

                children++;

                dfs(nei, node);

                low[node] = min(low[node], low[nei]);

                // root and 2 or more children
                if(parent == -1 && children > 1)
                    isAP[node] = true;

                // nei is only accessible thru node
                if(parent != -1 && low[nei] >= disc[node]) 
                    isAP[node] = true;  
            }
            // backedge, update low
            else {
                low[node] = min(low[node], disc[nei]);
            }
        }
    };

    for(int i=0; i<n; i++) {
        if(disc[i] == -1)
            dfs(i, -1);
    }

    vector<int> critNodes;
    for(int i=0; i<n; i++) {
        if(isAP[i])
            critNodes.push_back(i);
    }
    return critNodes;
}



int main() {

    int n = 4;
    vector<vector<int>> edges = {{0,1}, {1,2}, {2,0}, {1,3}};
    auto x = criticalNodes(n, edges);

    n = 5;
    edges = {{0,1}, {1,2}, {2,3}, {3,4}};
    x = criticalNodes(n, edges);


    return 0;
}