/*
============================================
dec 16
    last dec 14
============================================
dp and graph focus
============================================


============================================
Problem 7
============================================

Problem 7 — Accounts Merge

approach
    emails belong to a name
    but the name is not guarenteed to be unique

    so instead we use index
        we maintain a mapping

    now when we come across a duplicate mail id
        we want to merge all mail ids for thoses indexes
            [john] = [a,b]
            [mary] = [m]
            [john] = [a,c]

        since lookup is on mail ("a")
        we map 
            mail -> idx

        [a] = 0
        [b] = 0
        [m] = 1
        [a] = 2
        [c] = 2

        we merge 0,2 using a dsu

        next we contruct the answer using the map
        

time
    N = name
    M = total mails
    U = unique mails
    dsu
        init O(N)
    
    email mapping to idx
        O(M * &(N))

    grouping unique mails
        O(U * &(N))

    sorting merged mails
    O(UlogU)

    collect mails
        O(U)

    total
        N + M*&(N) + UlogU

space
    N+M

vector<vector<string>> mergeAccounts(vector<vector<string>> &accounts) {
    vector<vector<string>> res;
    if(accounts.empty())
        return res;

    unordered_map<string, int> mails;
    int n = accounts.size();
    DSU dsu(n);

    for(int i=0; i<n; i++) {
        for(int j=1; j<accounts[i].size(); j++) {
            if(mails.count(accounts[i][j])) {
                dsu.unite(mails[accounts[i][j]], i);
            }
            else{
                mails[accounts[i][j]] = i;
            }            
        }
    }

    // iterate thru the mails to construct the answer
    unordered_map<int, vector<string>> preans;
    for(auto &[email, idx] : mails) {
        int parent = dsu.find(idx);
        preans[parent].push_back(email);
    }

    for(auto &[idx, emails] : preans) {
        vector<string> temp = {accounts[idx][0]};
        sort(emails.begin(), emails.end());
        temp.insert(temp.end(), emails.begin(), emails.end());
        res.push_back(temp);
    }
    return res;
}
  
============================================
Problem 8
============================================

Problem 8 — Number of Islands II (LC 305)

approach
    we get operations that make water into land
    after each op return total islands

    maybe some ops combined islands

    a brute force approach is to count each island after every operation
        R*C*4* total ops

    a better approach to use a DSU to find if components are connected
    since we are using a grid
        we flatten the grid with x*c + y

    now time complexity becomes
        numOps * &(N*M)


time 
    r*c dsu init
    E = all pos
    each dsu unite
        &(r*c)
    total ops
        E*&(r*c)
space
    r*c dsu
    r*c grid
    ans
        O(E)
code:
vector<int> numIslands(int m, int n, vector<pair<int,int>> &positions) {
    vector<int> res;
    if(positions.empty())
        return res;

    DSU dsu(m*n);

    vector<vector<int>> grid(m, vector<int>(n, 0));

    vector<pair<int,int>> dirs = {{0,1}, {0,-1}, {1,0}, {-1,0}};

    int total_land = 0;

    for(auto &[x,y] : positions) {

        int flat = x*n + y;        

        // 1. already land, do nothing
        if(grid[x][y] == 1)
            continue;

        total_land++; // add land, check if any merges later

        for(auto &[dx, dy] : dirs) {
            int nx = x + dx;
            int ny = y + dy;

            if(nx < 0 || nx>=m || ny<0 || ny>=n)
                continue;

            // we have land next to us
            if(grid[nx][ny] == 1) {
                int next_flat = nx*n + ny;

                // if neighbours are different islands
                // now the islands reduce by 1
                if(dsu.unite(flat, next_flat)){
                    total_land--;
                }
            }                                    
        }   

        grid[x][y] = 1;
        
        res.push_back(total_land);
    }    

    return res;
}
*/

/*
time
    N = total stones
    R = maxR+1
    C = maxC+1
    dsu
        R*C

    unite
        N*&(R*C)

    stone lookup and loop
        O(1) + O(R) + O(1) + O(C)

    total O(N + R + C + N&(RC))

space
    space
        dsu
            RC
        map
            R
            C
    tota
        R + C + RC

code:
int removeStones(vector<pair<int,int>> &stones){
    int max_r = 0, max_c = 0;
    unordered_map<int, vector<int>> row_map;
    unordered_map<int, vector<int>> col_map;
    for(auto &[r,c] : stones) {
        max_r = max(max_r, r);
        max_c = max(max_c, c);
        row_map[r].push_back(c);
        col_map[c].push_back(r);
    }

    max_c++;
    max_r++;
    DSU dsu(max_r*max_c);

    int total_components = 0;

    for(auto &[r,c] : stones) {
        int flat = r*max_c + c;

        total_components++;

        for(int y : row_map[r]) {
            int new_flat = r*max_c + y;
            if(dsu.unite(flat, new_flat))
                total_components--;
        }
        for(int x : col_map[c]) {
            int new_flat = x*max_c + c;
            if(dsu.unite(flat, new_flat))
                total_components--;
        }
    }

    return stones.size() - total_components;
}


int removeStones2(vector<pair<int,int>> &stones){    
    unordered_map<int, int> rowId;
    unordered_map<int, int> colId;
    for(auto &[r,c] : stones) {
        if(!rowId.count(r)) 
            rowId[r] = rowId.size(); // assign sizes to new rows

        if(!colId.count(c)) 
            colId[c] = colId.size(); // assign sizes to new cols
    }
    
    int R = rowId.size();
    int C = colId.size();
    DSU dsu(R + C);

    

    for(auto &[r,c] : stones) {
        
        int rowNode = rowId[r];
        int colNode = R + colId[c]; // add the largest R

        dsu.unite(colNode, rowNode);
    }

    unordered_set<int> components;

    // rows already connect to each col, we want to know which row, connects back to another different row
    for(auto &[r,id] : rowId) {
        components.insert(dsu.find(id));
    }

    return stones.size() - components.size();

============================================
Problem 9
============================================

Problem 10 — Critical Connections in a Network (LC 1192)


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

