#include <algorithm>
#include <numeric>

using namespace std;

class Solution {
public:
    int nthMagicalNumber(int n, int a, int b) {
        constexpr long long MOD = 1'000'000'007LL;
        long long la = a;
        long long lb = b;
        long long lcm_ab = std::lcm(la, lb);

        long long low = min(la, lb);
        long long high = static_cast<long long>(n) * min(la, lb);

        while (low < high) {
            long long mid = low + (high - low) / 2;
            long long count = (mid / la) + (mid / lb) - (mid / lcm_ab);

            if (count < n) {
                low = mid + 1;
            } else {
                high = mid;
            }
        }

        return static_cast<int>(low % MOD);
    }
};