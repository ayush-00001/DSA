#include <algorithm>
#include <vector>

using namespace std;

class Solution {
public:
    int numRollsToTarget(int n, int k, int target) {
        constexpr long long MOD = 1'000'000'007LL;
        vector<long long> dp(target + 1, 0);
        dp[0] = 1;

        for (int dice = 1; dice <= n; ++dice) {
            vector<long long> next_dp(target + 1, 0);
            int max_sum = min(target, dice * k);

            for (int sum = dice; sum <= max_sum; ++sum) {
                long long ways = 0;
                int max_face = min(k, sum);

                for (int face = 1; face <= max_face; ++face) {
                    ways = (ways + dp[sum - face]) % MOD;
                }

                next_dp[sum] = ways;
            }

            dp = move(next_dp);
        }

        return static_cast<int>(dp[target] % MOD);
    }
};