/*
============================================
dec 5
    last dec 2
============================================
Problem 1
============================================
Burst Balloons — LC 312 (Hard)

    3,1,5,8

    we build from the bottom up
        if there is no ballon on the left and right we assume 1

    if we start from the all ballons
        we get burst ballon
            = ballon*left*right + f(rem)

        then we must manage the vector

    instead we add ballons
        we start with 1*first*1

    then we can check the next by going left or right
        f(i,j)
            cost = num[i-1] * nums[i] * nums[j+1]
            
            for k=i; k<j;k++
                cost = ...
                total = cost + f(i,k) + f(k+1, j)
code
    int f(int i, int j, vector<int> &a) {
        if(i>j)
            return 0;

        int best = 0;
        for(int k=i; k<=j; k++) {
            int cost = a[i-1] * a[k] * a[j+1];
            int total = cost + f(i,k-1,a) + f(k+1,j,a);
            best = max(best, total);
        }
        return best;
    }

    int burstBallons(vector<int> &nums) {

        int n = nums.size();

        // padd a with 1s on both sides
        vector<int> a(n+2, 1);    
        for(int i=0; i<n; i++) {
            a[i+1] = nums[i];
        }

        return f(1,n, a);
    }

    int main() {
        vector<int> nums = {3, 1, 5, 8};
        auto x = burstBallons(nums);
        return 0;
    }

============================================
Problem 2
============================================
Odd Even Linked List — LC 328

derivation
    we want all odds first followed by evens

    [1,2,3,4,5]
    keep odd at 1
    keep even at 2
    as long as we have nodes
    odd->next = even->next
        move odd ahead = odd = odd->next

    even->next = odd->next
        move even ahead even = even->next

    we have 2 situations for the end
        odd, even, NULL
        odd, NULL

    in the first case odd is already at the end, connect to even head
    in the second as well connect to even head
    while(even && even->next)

code
    Node* rearrange(Node* head) {
        if(!head)
            return nullptr;

        Node* evenHead = head->next;
        Node* odd = head;
        Node* even = head->next;    

        // since odd and even are 1 apart, 
        while(even && even->next) {
            
            odd->next = even->next; // what if its null
            odd = odd->next;
            
            even->next = odd->next;
            even = even->next;
        }
        odd->next = evenHead;
        return head;
    }

============================================
Problem 3
============================================
Search a 2D Matrix II — LC 240

derivation
    each row is sorted left to right
    each col is sorted top to bottom

    brute force is m*n scan

    if we start at the top right corner
        we can make a binary choice
            target larger than cell, do down
            target smaller than cell go left
        because of the ordering we can do this

    this reduces the time complexity to m+n

code
    bool contains(vector<vector<int>> &mat, int target) {
        if(mat.empty() || mat[0].empty())
            return false;

        int n = mat.size();
        int m = mat[0].size();

        int r = 0;
        int c = m-1;

        while(r<n && c>=0) {
            int cell = mat[r][c];
            if(cell == target) 
                return true;
            else if(cell > target)
                c--;
            else
                r++;
        }


        return false;
    }

============================================
Problem 4
============================================
Design a data structure that supports:
- insert(x) — insert an integer.
- remove(x) — remove one occurrence of an integer if present.
- getRandom() — return a random element, with each stored 
occurrence having equal probability.

insert(10)
insert(20)
insert(10)
    [10, 20, 10]

    getRandom() should return:
    - 10 with probability 2/3
    - 20 with probability 1/3

approach
    can we use a hashmap with <num, count>
    then when we add or remove, adjust the count
    if count == 0 erase

    to use a get random
        we need the actual vector
            [10,20,10]

    but now how to erase/remove in O(1)
        hashmap<num, vector<it*>>
*/


#include <vector>
#include <algorithm>
#include <unordered_map>
#include <unordered_set>
using namespace std;

class DS {
    private:
        vector<int> nums;
        unordered_map<int, unordered_set<int>> mpp;
        // set vs vector for erase in O(1) vs O(n)

    public:
        DS() = default;

        void insert(int val) {
            nums.push_back(val);
            mpp[val].insert(nums.size() - 1);            
        }

        bool erase(int val) {
            // where is val in nums?
            auto it = mpp.find(val);

            int curr_size = nums.size()-1;
            int idx = *it->second.begin();
            int last = nums[curr_size];
            nums[idx] = last;
            nums.pop_back();
            mpp[last].erase(curr_size);
        }
};


int main() {
    
    return 0;
}