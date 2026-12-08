/*

LC 381 — RandomizedCollection

    In LC 380, duplicates weren't allowed.
    Now duplicates are allowed.
    Consider these operations:

        insert(10);  // true
        insert(10);  // false? 
        insert(20);  // true

    insert(val)
        insert val even if it exists

    remove(val)
        remove one occurance of val

    getRandom()
        return element proportional to freq

    
all ops in O(1)

    we need vector to get rand working correctly
    we need index of elements to swap and pop
    we need to store more than 1 idx for any element
        mpp[num, vector<int>] 

        but to remove any idx from num
            we need O(n) scan of the vector
                we will never have dups in the vector
        so we go for an unordered_set instead
            insert O(1)
            erase O(1)

    indices<num, unordered_set<int>>
        mpp[1,{0,1}]
        mpp[2,{2,3}]

        erase(1)
            we take the first index of 1
                0
            find last num and its idx
                2 at 3

            nums[0] = 2
            mpp[1].erase(0)
            mpp[2].erase(last)
            mpp[2].insert(0)

            if mpp[1].empty()
                mpp.erase(1)
*/

#include <vector>
#include <unordered_map>
#include <unordered_set>
#include <stdexcept>
using namespace std;
class DS {
    private:
        vector<int> nums;
        unordered_map<int, unordered_set<int>> indices;

    public:
        DS() = default;

        bool insert(int val) {

            bool isPresent = indices[val].empty();

            indices[val].insert(nums.size());
            nums.push_back(val);
            
            return isPresent;
        }

        bool remove(int val) {

            auto it = indices.find(val);

            if(it == indices.end())
                return false; // not in DS

            int idx = *it->second.begin();
                
            int lastNum = nums.back();
            int lastIdx = nums.size() - 1;

            if(idx != lastIdx) {
                // swap and [pop later]
                nums[idx] = lastNum;

                // mpp bookkeeping
                indices[lastNum].erase(lastIdx);
                indices[lastNum].insert(idx);
            }

            // pop
            nums.pop_back();
            // bookkeeping
            it->second.erase(idx);
            if(it->second.empty())
                indices.erase(val);

            return true;            
        }

        int getRandom() {
            if(nums.empty())
                throw invalid_argument("DS is empty");
            return nums[rand() % nums.size()];
        }
};

int main() {
    DS ds;
    ds.insert(1);
    ds.insert(2);
    ds.insert(3);
    ds.remove(1);
    ds.remove(2);
    auto x = ds.getRandom();
    ds.insert(3);
    ds.insert(3);
    x = ds.getRandom();
    ds.remove(3);
    ds.remove(3);

    return 0;
}