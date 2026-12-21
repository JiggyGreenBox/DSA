#include <iostream>
#include <vector>
#include <unordered_map>
#include <unordered_set>
using namespace std;
/*
There are n stones at integer coordinate points on a 2D plane, with
at most one stone per coordinate point. Some stones need to be
removed.A stone can be removed if it shares the same row or the same
column as another stone that has not been removed.

Given an array of stones of length n where stones[i] = [xi, yi]
represents the location of the ith stone, return the maximum
possible number of stones that can be removed.
*/

/*
why did this code below fail?

because of chain of command 
1
1 1 1

    2 removals
        1
        - 1 1

        1
        - - 1

    3 removals
        1
        - 1 1

        -
        - 1 1

        -
        - - 1

so the order mattered

instead lets connect components using row and col
    then the number of removals is (total-in-component - 1)
    because the component will the last element not connected to anyone

    c1-1
    c2-1
    c3-1
    c4-1

    if all these are added, all c's == n
    and all -1's == comp-count

    so ans = (n - num_comps)
*/


class DSU {
public:
    vector<int> parent, size;

    DSU(int n) {
        parent.resize(n);
        size.resize(n, 1);
        for(int i=0; i<n; i++) parent[i] = i;
    }

    int find(int n) {
        if(parent[n] != n) {
            parent[n] = find(parent[n]);
        }
        return parent[n];
    }    

    bool unite(int u, int v) {
        u = find(u);
        v = find(v);
        if(u == v) 
            return false;
        
        if(size[u] < size[v]) 
            swap(u,v);
            
        parent[v] = u;
        size[u] += size[v];
        return true;
    }    
};

int maxRemove(vector<vector<int>>& stones, int n) {
    int max_row = 0, max_col = 0;
    for(auto& s : stones) {
        max_row = max(max_row, s[0]);
        max_col = max(max_col, s[1]);
    }

    DSU ds(max_row + max_col + 2);

    unordered_set<int> nodes;
    for(auto& s : stones) {
        
        int row = s[0];
        int col = s[1] + max_row + 1;

        ds.unite(row, col);

        nodes.insert(row);
        nodes.insert(col);
    }

    int components = 0;
    for(auto it : nodes) {
        if(ds.find(it) == it) 
            components++;
    }
    return n - components;
}

int main() {
    return 0;
}

/*
better version with coordinate compression
*/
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
    // rows already connect to each col, 
    // we want to know which row, connects back to another different row
    for(auto &[r,id] : rowId) {
        components.insert(dsu.find(id));
    }

    return stones.size() - components.size();
}