#include <vector>
#include <deque>
#include <algorithm>

using namespace std;

class Solution {
public:
    int shortestSubarray(vector<int>& nums, int k) {
        int n = nums.size();
        vector<long long> pref(n + 1, 0);
        for (int i = 0; i < n; ++i) {
            pref[i + 1] = pref[i] + nums[i];
        }

        int ans = n + 1;
        deque<int> dq; // Stores indices with strictly increasing pref values

        for (int i = 0; i <= n; ++i) {
            // Check valid subarrays starting at dq.front() and ending at i - 1
            while (!dq.empty() && pref[i] - pref[dq.front()] >= k) {
                ans = min(ans, i - dq.front());
                dq.pop_front();
            }

            // Keep prefix sums in the deque strictly increasing
            while (!dq.empty() && pref[i] <= pref[dq.back()]) {
                dq.pop_back();
            }

            dq.push_back(i);
        }

        return ans <= n ? ans : -1;
    }
};