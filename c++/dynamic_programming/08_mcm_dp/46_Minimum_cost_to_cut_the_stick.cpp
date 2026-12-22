/*
Minimum cost to cut the stick
    [https://takeuforward.org/practice/dsa/minimum-cost-to-cut-the-stick?category=mcm-dp&source=strivers-a2z-dsa-sheet]

Given a wooden stick of length n units. The stick is labelled from 0 
to n. Given an integer array cuts where cuts[i] denotes a position 
you should perform a cut at. Perform the cuts in any order, you can 
change the order of the cuts as you wish.

The cost of one cut is the length of the stick to be cut, the total 
cost is the sum of costs of all cuts. When a stick is cut, it will be 
split into two smaller sticks (i.e. the sum of their lengths is the 
length of the stick before the cut). Return the minimum total cost of 
the cuts.

Example 1:
    Input : n = 7, cuts = [1, 3, 4, 5]

    Output : 16

    Explanation : Using cuts order = [1, 3, 4, 5] as in the input leads 
    to the following scenario:

    The first cut is done to a rod of length 7 so the cost is 7. The 
    second cut is done to a rod of length 6 (i.e. the second part of the 
    first cut), the third is done to a rod of length 4 and the last cut 
    is to a rod of length 3. The total cost is 7 + 6 + 4 + 3 = 20.



    Rearranging the cuts to be [3, 5, 1, 4] for example will lead to a 
    scenario with total cost = 16 (as shown in the example photo 7 + 4 + 
    3 + 2 = 16).

Example 2:
    Input : n = 7, cuts = [1, 3, 6]

    Output : 14

    Explanation : The optimal order for cutting the stick is [3, 1, 6].

    The cost will be => 7 + 3 + 4 => 14.
*/

/*
approach
    we can define the recurrence as
    f(i,j)
        min cost to cut the stick between i and j

    f(i,j, cuts)
        cost = len(i,j)

        int total = INT_MAX;
        for(int k=0; k<cuts.size(); k++)
            cut = cuts[k]

            if(cut > i && cut < j)
                total = min(total, f(i,cut) + f(cut,j))
        
        if(total != INT_MAX)
            return cost + total
*/

#include <vector>
#include <algorithm>
#include <climits>
#include <assert.h>
using namespace std;

/*
my derivation version
    doesnt use indexes
    doesnt use augmentations
        easier to understand
*/
int f0(int i, int j, vector<int> &cuts) {
    int cost = j-i;

    int total = INT_MAX;

    for(int k=0; k<cuts.size(); k++) {
        int cut = cuts[k];

        if(cut > i && cut < j) {
            total = min(total, f0(i, cut, cuts) + f0(cut,j, cuts));
        }
    }

    return total == INT_MAX ? 0 : cost + total;
}
int minCost0(int n, vector<int>& cuts){
    // sort cuts?
    return f0(0, n, cuts);
}


/*
canonical recurrance
    use indexes
    use augmentations
        tricker to understand

    [cuts]
        we add 0[cuts]n
            then the cost is n-0

        for each cut the reason we do f(i,k-1) and f(k+1,j) is
        0 [1,2,3,4] 7
            becomes, at idx3
                0[1,2]3  3[4]7
                so the cost formula holds
*/
int f(int i, int j, vector<int> &cuts) {

    if(i>j)
        return 0;

    int cost = cuts[j+1] - cuts[i-1];
    int best = INT_MAX;    

    for(int k=i; k<=j; k++) {  
        int total = cost + f(i, k-1, cuts) + f(k+1, j, cuts);
        best = min(best, total);
    }

    return best;
}
int minCost1(int n, vector<int> cuts){
    cuts.push_back(0);
    cuts.push_back(n);
    sort(cuts.begin(), cuts.end());
    int m = cuts.size()-2;
    return f(1, m, cuts);
}


int memo(int i, int j, vector<int> &cuts, vector<vector<int>> &dp) {

    if(i>j)
        return 0;

    if(dp[i][j] != -1)
        return dp[i][j];

    int cost = cuts[j+1] - cuts[i-1];
    int best = INT_MAX;    

    for(int k=i; k<=j; k++) {  
        int total = cost + memo(i, k-1, cuts, dp) + memo(k+1, j, cuts, dp);
        best = min(best, total);
    }

    return dp[i][j] = best;
}
int minCost2(int n, vector<int> cuts){
    cuts.push_back(0);
    cuts.push_back(n);
    sort(cuts.begin(), cuts.end());
    int m = cuts.size()-2;
    vector<vector<int>> dp(m+1, vector<int>(m+1, -1));
    return memo(1, m, cuts, dp);
}

// time m^3, space m^2
int minCost3(int n, vector<int> cuts){
    cuts.push_back(0);
    cuts.push_back(n);
    sort(cuts.begin(), cuts.end());
    int m = cuts.size()-2; 
       
    vector<vector<int>> dp(m+2, vector<int>(m+2, 0));

    /*
    memoization
        2d square table

             |  0  1  3  4  5  7
             | 
             |  0  1  2  3  4  5
        -----|-------------------
        0  0 |  0
        1  1 |     3  7 10 16 
        3  2 |        3  6 12
        4  3 |        2  6 
        5  4 |           3
        7  5 |              0

        the entire dp mat can be defaulted to 0
        find dependencies
            cost = cuts[j+1] - cuts[i-1]

            for k=i; k<=j; k++
                best = cost + dp[i][k-1] + dp[k+1][j]
            dp[i][j] = best
         
        f(4,4)
            cost + 0 + 0
        f(3,3)
            cost + 0 + 0
        f(3,4)
            cost + f(3,3) + f(4,3)
            4 + 2 + 0

        f(2,3)
            4 + 3 + 
    */

    for(int i=m; i>=1; i--) {
        for(int j=i; j<=m; j++) {

            if(i>j) break;

            int cost = cuts[j+1] - cuts[i-1];
            int best = INT_MAX;    

            for(int k=i; k<=j; k++) {  
                int total = cost + dp[i][k-1] + dp[k+1][j];
                best = min(best, total);
            }
            dp[i][j] = best;
        }
    }

    return dp[1][m];
}

int main() {
    int n = 7;
    vector<int> cuts = {1, 3, 4, 5};
    
    assert(minCost1(n, cuts) == 16);
    assert(minCost2(n, cuts) == 16);    
    assert(minCost3(n, cuts) == 16);    

    n = 7;
    cuts = {1, 3, 6};
    // x = minCost0(n, cuts);
    // x = minCost1(n, cuts);
    assert(minCost1(n, cuts) == 14);
    assert(minCost2(n, cuts) == 14); 
    assert(minCost3(n, cuts) == 14);    

    return 0;
}