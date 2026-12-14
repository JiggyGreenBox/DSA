#include <istream>
#include <queue>
#include <vector>
using namespace std;

class Solution{
private:
    bool dfs(int node, int parent, int visited[], vector<int> adj[]) {
        visited[node] = 1;

        for(int child : adj[node]) {
            if(!visited[child]) {
                if(dfs(child, node, visited, adj)) 
                    return true;
            }
            else if(parent != child) {
                return true;
            }
        }
        return false;        
    }

public:
    bool isCycle(int V, vector<int> adj[]) {
        int visited[V] = {0};
        for(int i=0; i<V; i++) {
            if(!visited[i]){
                if(dfs(i, -1, visited, adj)) 
                    return true;
            }            
        }
        return false;
    }
};

bool hasCycle(int V, vector<vector<int>>& adj) {

    vector<int> vis(V, 0);

    for (int start = 0; start < V; start++) {

        if (vis[start]) 
            continue;

        queue<pair<int,int>> q;
        q.push({start, -1});
        vis[start] = 1;

        while (!q.empty()) {

            auto [node, parent] = q.front();
            q.pop();

            for (int neigh : adj[node]) {

                if (!vis[neigh]) {

                    vis[neigh] = 1;
                    q.push({neigh, node});

                }
                else if (neigh != parent) {

                    return true;
                }
            }
        }
    }

    return false;
}

bool dfs3state(int node, vector<vector<int>> &adj, vector<int> &state) {
    state[node] = 1; // visiting

    for(int nei : adj[node]) {
        if(state[nei] == -1) {
            if(dfs3state(nei, adj, state))
                return true;
        }
        else if(state[nei] == 1) {
            return true; // cycle
        }
    }

    state[node] = 2;
    return false;
}

bool hasDFSCycle(int n, vector<vector<int>> &adj) {
    vector<int> state(n, -1); // -1, not visited

    for(int i=0; i<n; i++) {
        if(state[i] == -1) {
            if(dfs3state(i, adj, state))
                return true;
        }
    }
    return false;
}

bool dfs_cycle(
    int node, 
    vector<vector<int>> &adj, 
    vector<int> &state,
    vector<int> &path,
    vector<int> &cycle
) {
    state[node] = 1; // visiting
    path.push_back(node);

    for(int nei : adj[node]) {
        if(state[nei] == -1) {
            if(dfs_cycle(nei, adj, state, path, cycle))
                return true;
        }
        else if(state[nei] == 1) {
            // find starting point of cycle
            for(int i=0; i<path.size(); i++) {
                if(path[i] == nei) {
                    cycle.assign(path.begin() + i, path.end());
                    cycle.push_back(nei); // optional close loop back with duplicate
                    return true;
                }
            }            
        }
    }

    state[node] = 2;
    path.pop_back();
    return false;
}

vector<int> returnCycle(int n, vector<vector<int>> &adj) {
    vector<int> state(n, -1); // -1, not visited
    vector<int> path;
    vector<int> cycle;

    for(int i=0; i<n; i++) {
        if(state[i] == -1) {
            if(dfs_cycle(i, adj, state, path, cycle))
                return cycle;
        }
    }
    return {};
}

int main() {

    // int V = 6;
    // vector<int> adj[V] = {
    //     {1, 3}, 
    //     {0, 2, 4}, 
    //     {1, 5}, 
    //     {0, 4}, 
    //     {1, 3, 5}, 
    //     {2, 4}
    // };

    int numNodes = 4;
    vector<vector<int>> adj(numNodes);

    // Example with a cycle: 0 -> 1 -> 2 -> 1, and 2 -> 3
    adj[0].push_back(1);
    adj[1].push_back(2);
    adj[2].push_back(1);
    adj[2].push_back(3);

    auto x = hasDFSCycle(numNodes, adj);
    auto y = returnCycle(numNodes, adj);

    return 0;
}

/*
Suppose the graph is directed and you need to detect a cycle, but you 
cannot use recursion because the graph might have 200,000 vertices.

kahns topo sort
    Build adjacency list	O(V + E)
    Calculate indegrees	    O(E)
    BFS processing	        O(V + E)
    Total time	            O(V + E)
    Auxiliary space	        O(V + E)

*/
bool isCycle_iter(int n, vector<vector<int>>& edges) {
    vector<vector<int>> adj(n);
    vector<int> indegree(n, 0);

    for(auto &e : edges) {
        int u = e[0];
        int v = e[1];

        adj[u].push_back(v);
        indegree[v]++;
    }

    queue<int> q;

    for(int i = 0; i < n; i++) {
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

    return processed != n;
}