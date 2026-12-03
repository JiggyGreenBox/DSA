/*
============================================
dec 2
    last dec 1
============================================
Problem 1
============================================
Problem 1 of 6 — LeetCode 1293
Shortest Path in a Grid with Obstacles Elimination

You are given an m × n grid:
- 0 represents an empty cell.
- 1 represents an obstacle.
You can move up, down, left or right. You may eliminate at most k 
obstacles.

Return the minimum number of steps from (0,0) to (m-1,n-1). Return -1 
if no valid path exists.

    grid = {
        {0, 0, 0},
        {1, 1, 0},
        {0, 0, 0},
        {0, 1, 1},
        {0, 0, 0}
    };

    k = 1;

    // Output: 6


    grid = {
        {0, 1, 1},
        {1, 1, 1},
        {1, 0, 0}
    };

    k = 1;

    // Output: -1


approach
    each step in the grid is 1 step
    we want shortest dist to get from [0,0] to [m-1, n-1]
    we can use a queue with bfs
    the first to reach the end, has least steps

    but we can go thru an obstacle k time
    k is part of the state
    [x,y,k]

time complexity
    O(nmk) time traversal
space
    O(nmk) vis
    O(nmk) queue

code
    int minSteps(vector<vector<int>> &grid, int k) {

        if(grid.empty() || grid[0].empty())
            return -1;

        int m = grid.size();
        int n = grid[0].size();
        vector<vector<vector<bool>>> vis(m, vector<vector<bool>>(n, vector<bool>(k+1, false)));

        queue<tuple<int,int,int>> q;
        q.push({0,0,k});
        vis[0][0][k] = 1;
        int steps = 0;

        int dx[] = {1,-1,0,0};
        int dy[] = {0,0,1,-1};

        while(!q.empty()) {
            int sz = q.size();

            while (sz--)
            {
                auto &[x,y,K] = q.front();
                q.pop();

                if(x == m-1 && y == n-1)
                    return steps;

                for(int j=0; j<4; j++) {
                    int nx = x + dx[j];
                    int ny = y + dy[j];

                    if(nx<0 || nx>=m || ny<0 || ny>=n)
                        continue;

                    int newK = K - grid[nx][ny];

                    if(newK >= 0 && !vis[nx][ny][newK]) {
                        vis[nx][ny][newK] = 1;
                        q.push({nx, ny, newK});
                    }                
                }
            }   
            steps++;     
        }    
        return -1;
    }

    int main() {
        vector<vector<int>> grid = {
            {0, 0, 0},
            {1, 1, 0},
            {0, 0, 0},
            {0, 1, 1},
            {0, 0, 0}
        };
        int k = 1;

        auto x = minSteps(grid, k);

        return 0;
    }


============================================
Problem 2
============================================
Binary Tree Right Side View — LeetCode 199

approach
    use bfs to process the tree level by level
    then process the first/last child of the level

    time 
        O(n) every node is visited once
    space
        O(n) every node is pushed into q
        O(logn)


code
    struct Node {
        int val;
        Node* left;
        Node* right;
        Node(int val) : val(val), left(nullptr), right(nullptr) {}
    };

    vector<int> rightView(Node *root) {
        if(!root)
            return {};

        queue<Node*> q;
        q.push(root);

        vector<int> ans;
        while(!q.empty()) {
            int sz = q.size();
            int count = 0;
            while(sz--) {

                auto node = q.front();
                q.pop();

                if(count == 0)
                    ans.push_back(node->val);
                
                if(node->right)
                    q.push(node->right);

                if(node->left)
                    q.push(node->left);

                count++;
            }
        }
        return ans;
    }

    int main() {
        
        Node *root = new Node(1);
        root->left = new Node(2);
        root->right = new Node(3);
        root->left->right = new Node(5);
        root->left->right->right = new Node(6);
        root->right->right = new Node(4);

        auto x = rightView(root);

        return 0;
    }


============================================
Problem 3
============================================
Problem 3 of 6 — Medium

coins = {1, 2, 5};
amount = 11;

// Output: 3
// 5 + 5 + 1


approach
    we can have a rec solution
    where :

    f(idx, sum_rem)
        return number of coins to form sum_rem
        pick or skip

    f(idx, sum_rem)
        pick = 0
        if()

    rec time complexity
        2^n time, n stack space


    memoization
        2n time, n stack space, dp space n*sum
            dp range 0..n-1, sum [0..amount]

    tabulation
        base cases become prefilled in dp table
        dp[n][0] = 0

        we need idx / idx+1
        also we need num-sum already computed for reuse
        sum 0..sum

    time 
        n*amount
        space n*amount

============================================
Problem 4
============================================
Validate Binary Search Tree — LeetCode 98
    
    approach
        a BST has the property that left child is left that the parent nodes
        and right child is greater than the parent nodes

    hence we have 2 limits
        left_max, right_max
        node has to be between these

    time complexity
        each node is visited O(n)

        space O(1)
            stack o(h)
                O(logn) balanced
                O(n) skewed

code
    struct Node {
        int val;
        Node* left;
        Node* right;
        Node(int val) : val(val), left(nullptr), right(nullptr) {}
    };

    bool checkNode(long long left_min, Node* node, long long right_max) {

        if(!node)
            return true;

        if(node->val <= left_min || node->val >= right_max)
            return false;

        bool left   = checkNode(left_min, node->left, node->val);
        bool right  = checkNode(node->val, node->right, right_max);
        return left && right;
    }

    bool validBST(Node* node) {
        if(!node)
            return false;

        return checkNode(LLONG_MIN, node, LLONG_MAX);
    }

============================================
Problem 5
============================================
Longest Increasing Subsequence — LeetCode 300

time n^2
space n
*/
#include <vector>
#include <assert.h>
#include <tuple>
#include <queue>
#include <algorithm>
#include <climits>
using namespace std;

int LIS(vector<int> &nums) {
    int n = nums.size();
    vector<int> dp(n, 1);

    int LIS = 1;
    for(int i=0; i<n; i++) {
        for(int j=0; j<i; j++) {
            if(nums[i] > nums[j]) {
                dp[i] = max(dp[i], 1 + dp[j]);
                LIS = max(LIS, dp[i]);
            }            
        }
    }
    return LIS;
}

// nlogn time
// n space
int LIS2(vector<int> &nums) {
    int n = nums.size();
    if(n == 0)
        return 0;

    vector<int> tails;
    tails.push_back(nums[0]);
    
    for(int i=1; i<n; i++) {

        int num = nums[i];
        if(num > tails.back()) {
            tails.push_back(num);
        }
        else {
            auto it = lower_bound(tails.begin(), tails.end(), num);
            *it = num;
        }
    }
    return tails.size();;
}

int main() {
    
    
    vector<int> nums = {10, 9, 2, 5, 3, 7, 101, 18};
    nums = {1,2,3};

    // Output: 4
    // One LIS: {2, 3, 7, 101}
    auto x = LIS(nums);
    x = LIS2(nums);

    return 0;
}