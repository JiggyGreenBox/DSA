#include <iostream>
#include <vector>
#include <queue>
#include <assert.h>
#include <tuple>
#include <climits>
using namespace std;


/*



Your code currently doesn't keep track of a dist[] or stops[] array to "prune"
(skip) paths. It will push every possible path into the pq as long as stops <=
K. In a dense graph, this could lead to a Time Limit Exceeded (TLE) error
because the same node could be pushed into the queue thousands of times with
slightly different prices and stop counts.
*/

// if flight_1 = node_0-> node_1 -> 1000xNodes
// if flight_2 = node_0-> node_1 -> 1000xNodes
//      without state tracking, we visit all 1000xNodes again
int CheapestFlight(int n, vector<vector<int>> &flights,
                       int src, int dst, int K) 
{
    // 1. build adjacency list
    vector<pair<int, int>> adj[n]; // node, wt
    for(auto &flight : flights){
        int u = flight[0];
        int v = flight[1];
        int price = flight[2];

        adj[u].push_back({v, price}); // directed Graph        
    }

    // 2. pq
    using T = tuple<int, int, int>; // price, k, node
    priority_queue<T, vector<T>, greater<T>> pq;
    pq.push({0, 0, src});

    while(!pq.empty()) {
        auto [price, stops, node] = pq.top();
        pq.pop();

        // return condition
        if(node == dst) return price;

        // only check connected nodes if stops<=k
        if(stops <= K) {
            for(auto [nei, nei_price] : adj[node]) {
                pq.push({price + nei_price, stops+1, nei});
            }
        }
    }


    return -1;
}

// dijkstras with state tracking, cannonical solution
int CheapestFlight2(int n, vector<vector<int>> &flights,
                       int src, int dst, int K) 
{
    // 1. adjacency list
    vector<vector<pair<int,int>>> adj(n);
    for(auto& f : flights) {
        adj[f[0]].push_back({f[1], f[2]});
    }

    // 2. pq
    using T = tuple<int, int, int>; // cost, node, stops
    priority_queue<T, vector<T>, greater<T>> pq;
    pq.push({0, src, 0});

    vector<int> stops(n, INT_MAX);

    while(!pq.empty()) {
        auto [cost, node, k] = pq.top();
        pq.pop();

        if(node == dst) return cost; // pq guarantees the first, is the cheapest

        // since we have ordered by price
        // if we come back to the same node with same stops
        // we will not visit
        if(k>K || k>stops[node]) continue;

        stops[node] = k;

        for(auto [nei, price] : adj[node]) {
            pq.push({cost+price, nei, k+1});
        }
    }
    return -1;
}


// normal BFS with queue, we use stops as the limiting factor
int CheapestFlight3(int n, vector<vector<int>> &flights,
                       int src, int dst, int K) 
{
    // 1. adj list
    vector<vector<pair<int,int>>> adj(n);
    for(auto &f : flights) {
        adj[f[0]].push_back({f[1], f[2]});
    }

    // 2. queue, dist[]
    queue<pair<int,int>> q; // node, cost
    q.push({src, 0});

    vector<int> dist(n, INT_MAX);
    dist[src] = 0;

    int stops = 0;

    while(!q.empty() && stops <= K) {
        int size = q.size();

        while (size--) {
            auto [node, cost] = q.front();
            q.pop();

            for(auto [nei, price] : adj[node]) {
                if(cost + price < dist[nei]) {
                    dist[nei] = cost + price;
                    q.push({nei, dist[nei]});
                }
            }
        }
        stops++;
    }

    return dist[dst] == INT_MAX ? -1 : dist[dst];
}

/*
BFS (normal queue)
    O(K * E)
        works because stops are limited

Dijkstra version
    O(E log V)
        handles larger graphs better
*/

int main() {
    int src = 0;
    int dst = 3;
    int K = 1;    
    int n = 4;
    vector<vector<int>> flights  = {{0,1,100},
                                    {1,2,100},
                                    {2,0,100},
                                    {1,3,600},
                                    {2,3,200}};
    cout << CheapestFlight2(n, flights, src, dst, K) << endl;
    cout << CheapestFlight3(n, flights, src, dst, K) << endl;

    src = 0;
    dst = 2;
    K = 1;    
    n = 3;    
    flights  = {{0,1,100},
                {1,2,100},
                {0,2,500}};
                                    
    cout << CheapestFlight2(n, flights, src, dst, K) << endl;
    cout << CheapestFlight3(n, flights, src, dst, K) << endl;

    return 0;
}

/*
Observation

    Constraint is on stops, not cost.

    ↓

    Use BFS levels.

    Level i = paths using i flights.

    ↓

    Explore only up to K+1 flights.

    ↓

    Multiple paths may reach the same node.

    Keep only the cheapest cost seen so far (dist[]).

    ↓

    Answer = cheapest cost to destination within the allowed flights.
*/

/*
                 Cheapest Flights
                        |
             max K stops / K+1 edges
                        |
             ┌──────────┴──────────┐
             |                     |
          BFS levels           Dijkstra
             |                     |
       level = flights       state = (node, flights)
             |                     |
       process K+1 levels      min-heap by cost
             |                     |
       track cheapest cost     reject > K+1 flights
*/

// djiktras, pq, so dest

/*
time
    adj O(V+E)
    pq (V+E) log(V)

state space
    V*k
transitions
    E*K 

    pq time
        O(EK*log(EK))

dist table
    O(VK)

pq space
    O(EK)
    
    
*/
int cheapest1(int n, vector<vector<int>> flights, int k, int src, int dst) {

    // 1. construct adj
    vector<vector<pair<int, int>>> adj(n);
    for(auto &f : flights) {
        adj[f[0]].push_back({f[1], f[2]});
    }

    // 2. queue, vis
    vector<vector<int>> vis(n, vector<int>(k+2, INT_MAX));
    vis[src][k+1] = 0;

    
    using T = tuple<int,int, int>; // cost, node, flights_rem
    priority_queue<T, vector<T>, greater<T>> pq;
    pq.push({0, src, k+1});

    while(!pq.empty()) {
        auto [cost, node, flights_rem] = pq.top();
        pq.pop();

        if(node == dst) 
            return cost; // pq would give us the cheapest cost to reach dst, first
        
        if(flights_rem == 0)
            continue;

        for(auto &[nei, price] : adj[node]) {
            int newCost = cost + price;

            

            if(newCost < vis[nei][flights_rem-1]) {
                vis[nei][flights_rem-1] = newCost;
                pq.push({newCost, nei, flights_rem-1});
            }
        }
    }
    return -1; // dst wasnt reachable
}

/*
approach 2
    we have k+1 flights allowed atmost

    try take k+1 flights to find the best distance to src

    we store dist[nodes]

    each iteration is 1 flight
        we use 2 dist arrays to make sure we dont pollute date with iterations
        dist[1,2,4,INT_MAX]
            last was unreachable in the limit

    
    dry run
        {0, 1, 100},
        {1, 2, 100},
        {2, 3, 100},
        {0, 2, 500}

    prev = [0, INF, INF, INF]
    next = [0, INF, INF, INF]

    for 0,1, 100
        next[1] = min(next[1], prev[0] + 100) = 100

    prev = [0, INF, INF, INF]
    next = [0, 100, INF, INF]

    for 1,2, 100
        if prev[1] == INF?
            yes because flight 1 was not reached in the prev flight

            thats why we keep DS separate
                they separate reachablilit by flights

    

*/


int cheapest2(int n, vector<vector<int>> flights, int k, int src, int dst) {

    // 1. construct dist
    vector<int> prev(n, INT_MAX);
    prev[src] = 0;

    vector<int> next;

    // allow k+1 flights
    for(int i=0; i<=k; i++) {
        next = prev;

        for(auto &f : flights) {
            int u = f[0];
            int v = f[1];
            int wt = f[2];

            // was u reachable last flight
            // then take the next flight
            if(prev[u] != INT_MAX)
                next[v] = min(next[v], prev[u] + wt);
        }
        prev = next;
    }
    

    return prev[dst] == INT_MAX ? -1 : prev[dst]; // dst wasnt reachable
}

int main2() {    
    int n = 4;
    vector<vector<int>> flights = {
        {0, 1, 100},
        {1, 2, 100},
        {2, 3, 100},
        {0, 2, 500}
    };
    int src = 0;
    int dst = 3;
    int k = 1;

    auto x = cheapest2(n, flights, k, src, dst);

    assert(cheapest1(n, flights, k, src, dst) == 600); // 500 + 100 = 600


    n = 4;
    flights = {
        {0, 1, 100},
        {1, 2, 100},
        {2, 3, 100},
        {0, 2, 500}
    };
    src = 0;
    dst = 3;
    k = 2;

    assert(cheapest1(n, flights, k, src, dst) == 300); // 100 + 100 + 100 = 300

    return 0;
}