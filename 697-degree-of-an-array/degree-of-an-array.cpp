#include <algorithm>
#include <unordered_map>
#include <vector>

using namespace std;

class Solution {
public:
    int findShortestSubArray(vector<int>& nums) {
        unordered_map<int, int> count;
        unordered_map<int, int> first_idx;
        unordered_map<int, int> last_idx;

        int degree = 0;
        int min_len = static_cast<int>(nums.size());

        for (int i = 0; i < static_cast<int>(nums.size()); ++i) {
            int val = nums[i];
            if (first_idx.find(val) == first_idx.end()) {
                first_idx[val] = i;
            }
            last_idx[val] = i;
            count[val]++;

            int span = last_idx[val] - first_idx[val] + 1;
            if (count[val] > degree) {
                degree = count[val];
                min_len = span;
            } else if (count[val] == degree) {
                min_len = min(min_len, span);
            }
        }

        return min_len;
    }
};