/*
============================================
dec 14
    last dec 13
============================================
dp and graph focus
============================================


============================================
Problem 6
============================================


Problem statement

You are given n nodes labelled from 1 to n, and a list of undirected 
edges.

Initially, every node is disconnected. Each edge connects two nodes.

You are guaranteed that the graph started as a tree, and then exactly 
one additional edge was added. This extra edge connects two different 
nodes and was not already present.

Return the edge that can be removed so that the resulting graph is a 
tree again.

If multiple answers are possible, return the edge that appears last 
in the input.

approach
    since the graph is a tree, all nodes have a common parent (root)
    when we are traversing the graph, we will encounter an edge that already has the same parent
    this is the violation

    we can use a disjoint set
    edges = {
        {1, 2},
        {2, 3},
        {3, 4},
        {1, 4},
        {1, 5}
    };

    if(find(1) != find(2))
        merge(1,2)

    do this..
        fails at 
            find(1) != find(4)
                remove this edge

time complexity
    find, unite
        O(&(V))
        for each edge
        O(E*&(V))

    space
        O(2V)

code:
class DSU {
    private:
        vector<int> size;
        vector<int> parent;
    public: 
        DSU(int n) {
            size.assign(n, 1);
            parent.resize(n);
            iota(parent.begin(), parent.end(), 0);
        }

        int find(int node) {
            if(parent[node] == node)
                return node;
            return parent[node] = find(parent[node]); // path compression
        }

        bool unite(int u, int v) {
            u = find(u);
            v = find(v);

            if (u == v) 
                return false; // Prevents doubling size when already connected

            if(size[u] < size[v])
                swap(u,v);

            parent[v] = u;
            size[u] += size[v];
            return true;
        }
};

vector<int> findRedundantConnection(vector<vector<int>> &edges) {
    int n = edges.size();
    DSU dsu(n+1);
    vector<int> answer;

    for(auto &e: edges) {
        int u = e[0];
        int v = e[1];

        if(!dsu.unite(u, v)) {
            answer = e;
        }        
    }
    return answer;
}
*/

#include <vector>
#include <numeric>
using namespace std;

