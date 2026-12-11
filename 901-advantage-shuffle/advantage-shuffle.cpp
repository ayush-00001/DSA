#include <vector>
#include <algorithm>
#include <utility>

class Solution {
public:
    std::vector<int> advantageCount(std::vector<int>& nums1, std::vector<int>& nums2) {
        int n = nums1.size();
        std::vector<int> ans(n);
        
        // Pair each element in nums2 with its original index
        std::vector<std::pair<int, int>> sortedNums2(n);
        for (int i = 0; i < n; ++i) {
            sortedNums2[i] = {nums2[i], i};
        }
        
        // Sort both arrays in ascending order
        std::sort(nums1.begin(), nums1.end());
        std::sort(sortedNums2.begin(), sortedNums2.end());
        
        int left = 0;      // Points to the smallest available element in nums1
        int right = n - 1; // Points to the largest available element in nums1
        
        // Process nums2 from largest to smallest
        for (int i = n - 1; i >= 0; --i) {
            int val = sortedNums2[i].first;
            int originalIdx = sortedNums2[i].second;
            
            // If the largest available in nums1 can beat val, use it
            if (nums1[right] > val) {
                ans[originalIdx] = nums1[right];
                --right;
            } else {
                // Otherwise, sacrifice the smallest available element
                ans[originalIdx] = nums1[left];
                ++left;
            }
        }
        
        return ans;
    }
};