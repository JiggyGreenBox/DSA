/*
Shortest common supersequence
    [https://takeuforward.org/practice/dsa/shortest-common-supersequence?category=dp-on-strings&source=strivers-a2z-dsa-sheet&tab=problem]

Given two strings str1 and str2, find the shortest common 
supersequence.

The shortest common supersequence is the shortest string that 
contains both str1 and str2 as subsequences.

Note: The problem may have multiple valid answers. Since the return 
type is a string, the judge will output 1 if your returned string is 
a valid shortest common supersequence and 0 otherwise.

Example 1:
    Input: str1 = "mno", str2 = "nop"

    Output: "mnop"

    Explanation: The shortest common supersequence is "mnop". It contains 
    "mno" as the first three characters and "nop" as the last three 
    characters, thus including both strings as subsequences.

Example 2:
    Input: str1 = "dynamic", str2 = "program"

    Output: "dynprogramic"

    Explanation: The shortest common supersequence is "dynprogramic". It 
    includes all characters from both "dynamic" and "program", with 
    minimal overlap. For example, "dynamic" appears as "dyn...amic" and 
    "program" appears as "...program..." within "dynprogramic".

Example 3:
    Input: str1 = "apple", str2 = "orange"

    Output:
    "orapplnge"
*/

#include <string>
#include <algorithm>
#include <vector>
#include <assert.h>
using namespace std;

string shortestCommonSupersequence1(string a, string b) {

    int n = a.size();
    int m = b.size();

    // LCS
    vector<vector<int>> dp(n+1, vector<int>(m+1, 0));

    for(int i=n-1; i>=0; i--) {
        for(int j=m-1; j>=0; j--) {
            if(a[i] == b[j]) {
                dp[i][j] = 1 + dp[i+1][j+1];
            }
            else {
                dp[i][j] = max(dp[i+1][j], dp[i][j+1]);
            }
        }
    }

    string ans;
    int i=0;
    int j=0;
    while(i < n && j < m) {
        if(a[i] == b[j]) {
            ans += a[i];
            i++;
            j++;
        }
        // dp[i+1][j]  // Skip current character of A
        // dp[i][j+1]  // Skip current character of B
        // up > left?
        else if(dp[i+1][j] > dp[i][j+1]) {
            ans += a[i];  // add character from A, (table has A rows, B cols)
            i++;            
        }
        else {
            ans += b[j];  // add character from B, (table has A rows, B cols)
            j++;            
        }
    }

    /*
    dp[i][j]
        i how much of A is left
        j how much of B is left
    */

    // add remaining chars from A
    // rows remaining
    while(i < n) {
        ans += a[i];
        i++;
    }

    // add remaining chars from B
    // cols remaining
    while(j < m) {
        ans += b[j];
        j++;
    }

    // reverse(ans.begin(), ans.end());
    return ans;
}


/*
  | n o p -
--|-----------
m | 2 1 0 0
n | 2 1 0 0
o | 1 1 0 0
- | 0 0 0 0


i=0;j=0
m != n
    2 > 1
        push m; i++
    n==n
        push n; i++; j++
    o==o
        push o; i++; j++

    push remaining j
        push p

mnop
*/


int main() {
    string str1 = "mno";
    string  str2 = "nop";
    auto x = shortestCommonSupersequence1(str1, str2);
    assert(shortestCommonSupersequence1(str1, str2) == "mnop");

    str1 = "dynamic"; str2 = "program";
    str1 = "program"; str2 = "dynamic";
    x = shortestCommonSupersequence1(str1, str2);
    assert(shortestCommonSupersequence1(str1, str2) == "dynprogramic"); // "progrdynamic"    
    return 0;
}