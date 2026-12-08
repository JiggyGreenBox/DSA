#include <bits/stdc++.h>
using namespace std;

/*
LC 380 no duplicates allowed
    we need O(1) insert
    O(1) random
        vector
        
    we also need O(1) delete
        now vector isnt enough
    
    we use a technique of swap to end of vector and pop
    we need to know the idx of the element to delete for this
    we maintain
        unordered_map<num, idx> mpp


*/

class DS {
    private:
        vector<int> nums;
        unordered_map<int, int> index; // num, idx

    public:
        DS() = default;

        bool insert(int val) {
            if(index.count(val))
                return false; // no duplicates

            index[val] = nums.size();
            nums.push_back(val);

            return true;
        }

        bool remove(int val) {
            if(!index.count(val))
                return false; // not in our DS

            int idx = index[val];
            int last = nums.back();

            nums[idx] = last;
            index[last] = idx;

            index.erase(val);            
            nums.pop_back();

            return true;
        }

        int getRandom() {
            if(nums.empty())
                throw invalid_argument("empty vector");
            return nums[rand() % nums.size()]; // notice we dont need size-1, this op is bound as [0,size) non inclusive
        }
};

int main() {
    DS ds;
    ds.insert(1);
    ds.insert(2);
    ds.insert(3);
    auto x = ds.getRandom();
    ds.remove(1);
    ds.remove(2);
    x = ds.getRandom();
    return 0;
}