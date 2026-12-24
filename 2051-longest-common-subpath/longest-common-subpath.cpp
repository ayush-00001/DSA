class Solution {
    static constexpr long long MOD1 = 1e9 + 7;
    static constexpr long long MOD2 = 1e9 + 9;
    static constexpr long long BASE1 = 100003;
    static constexpr long long BASE2 = 100019;

    // Pack two 32-bit hashes into a single 64-bit integer for fast hashing/lookup
    long long combine(long long h1, long long h2) {
        return (h1 << 32) | h2;
    }

    bool hasCommonSubpath(const vector<vector<int>>& paths, int len) {
        if (len == 0) return true;

        long long pow1 = 1, pow2 = 1;
        for (int i = 0; i < len - 1; ++i) {
            pow1 = (pow1 * BASE1) % MOD1;
            pow2 = (pow2 * BASE2) % MOD2;
        }

        unordered_set<long long> common;

        for (size_t i = 0; i < paths.size(); ++i) {
            const auto& path = paths[i];
            unordered_set<long long> current;
            long long h1 = 0, h2 = 0;

            for (int j = 0; j < path.size(); ++j) {
                long long val = path[j] + 1; // +1 so city 0 contributes to the hash
                h1 = (h1 * BASE1 + val) % MOD1;
                h2 = (h2 * BASE2 + val) % MOD2;

                if (j >= len - 1) {
                    long long key = combine(h1, h2);
                    if (i == 0) {
                        common.insert(key);
                    } else if (common.count(key)) {
                        current.insert(key);
                    }

                    // Remove leftmost element from rolling hash
                    long long leftVal = path[j - len + 1] + 1;
                    h1 = (h1 - leftVal * pow1 % MOD1 + MOD1) % MOD1;
                    h2 = (h2 - leftVal * pow2 % MOD2 + MOD2) % MOD2;
                }
            }

            if (i > 0) {
                common = move(current);
            }
            if (common.empty()) return false;
        }

        return true;
    }

public:
    int longestCommonSubpath(int n, vector<vector<int>>& paths) {
        // Sort by length so we start intersecting with the smallest path
        sort(paths.begin(), paths.end(), [](const vector<int>& a, const vector<int>& b) {
            return a.size() < b.size();
        });

        int low = 0, high = paths[0].size();
        int ans = 0;

        while (low <= high) {
            int mid = low + (high - low) / 2;
            if (hasCommonSubpath(paths, mid)) {
                ans = mid;
                low = mid + 1;
            } else {
                high = mid - 1;
            }
        }

        return ans;
    }
};