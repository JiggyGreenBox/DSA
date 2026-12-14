#include <iostream>
#include <vector>
#include <queue>
using namespace std;

vector<int> bellman_ford(int V, vector<vector<int>>& edges, int S) {
    // 1. dist
    vector<int> dist(V, 1e9);
    dist[S] = 0;

    for(int i=0; i<V-1; i++) {
        for(auto &e : edges) {
            int u = e[0];
            int v = e[1];
            int wt = e[2];
            if(dist[u] != 1e9 && dist[u] + wt < dist[v]) {
                dist[v] = dist[u] + wt;
            }
        }
    }

    // one last check for cycles
    // if any relaxation happens, cycle detected
    for(auto &e : edges) {
        int u = e[0];
        int v = e[1];
        int wt = e[2];
        if(dist[u] != 1e9 && dist[u] + wt < dist[v]) {
            return {-1};
        }
    }
    return dist;
}

int main() {
    return 0;
}

/*

  -5
0->1
    3
1->0

this is a negative cycle
    every node connected to this has undefined (-INF)



    vector<bool> affected(V, false);
    queue<int> q;

    // Find vertices that can still be relaxed
    for (auto [u, v, wt] : edges) {
        if (dist[u] != INF &&
            dist[u] + wt < dist[v]) {

            if (!affected[v]) {
                affected[v] = true;
                q.push(v);
            }
        }
    }

    // Propagate the effect of negative cycles
    while (!q.empty()) {
        int u = q.front();
        q.pop();

        for (int v : adj[u]) {
            if (!affected[v]) {
                affected[v] = true;
                q.push(v);
            }
        }
    }

*/
