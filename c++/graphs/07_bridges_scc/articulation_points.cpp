#include <vector>
#include <string>
#include <unordered_map>
#include <unordered_set>
#include <algorithm>
#include <functional>
#include <numeric>
using namespace std;

// https://neelmishra.github.io/blog/dsa/graphs/bridges-articulation-points/articulation-points.html

vector<int> apNodes(int n, vector<vector<int>> &connections) {
    vector<vector<int>> adj(n);
    for(auto &c : connections) {
        adj[c[0]].push_back(c[1]);
        adj[c[1]].push_back(c[0]);
    }

    vector<int> disc(n, -1);
    vector<int> low(n, -1);
    vector<bool> isAP(n, false);
    int timer = 0;

    vector<vector<int>> criticalEdges;

    function<void(int,int)> dfs = [&](int node, int parent) {
        disc[node] = low[node] = timer++;

        int children = 0;

        for(int nei : adj[node]) {
            if(nei == parent)
                continue;

            // backedge
            if(disc[nei] == -1) {
                children++;
                dfs(nei, node);

                low[node] = min(low[node], low[nei]);

                // root
                if(parent == -1 && children > 1)
                    isAP[node] = true;

                // non-root
                if(parent != -1 && low[nei] >= disc[node]) {
                    isAP[node] = true;
                }
            }
            else {
                
                low[node] = min(low[node], disc[nei]);
            }
        }
    };

    for(int i=0; i<n; i++) {
        if(disc[i] == -1)
            dfs(i, -1);
    }

    vector<int> apNodes;
    for(int i=0; i<n; i++) {
        if(isAP[i])
            apNodes.push_back(i);
    }
    
    return apNodes;
}


int main() {        

    int n = 4;
    vector<vector<int>> connections = {
        {0, 1},
        {1, 2},
        {2, 0},
        {1, 3}
    };

    auto x = apNodes(n, connections);

    n = 2;

    connections = {
        {0, 1}
    };
    x = apNodes(n, connections);

    


    return 0;
}