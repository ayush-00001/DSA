#include <algorithm>
#include <array>
#include <queue>
#include <utility>
#include <vector>

using namespace std;

class Solution {
public:
    int maxDistance(vector<vector<int>>& grid) {
        int n = static_cast<int>(grid.size());
        vector<vector<int>> dist(n, vector<int>(n, -1));
        queue<pair<int, int>> q;

        for (int r = 0; r < n; ++r) {
            for (int c = 0; c < n; ++c) {
                if (grid[r][c] == 1) {
                    dist[r][c] = 0;
                    q.push({r, c});
                }
            }
        }

        if (q.empty() || static_cast<int>(q.size()) == n * n) {
            return -1;
        }

        constexpr array<int, 4> dr = {-1, 1, 0, 0};
        constexpr array<int, 4> dc = {0, 0, -1, 1};
        int max_dist = -1;

        while (!q.empty()) {
            auto [r, c] = q.front();
            q.pop();

            for (int d = 0; d < 4; ++d) {
                int nr = r + dr[d];
                int nc = c + dc[d];

                if (nr >= 0 && nr < n && nc >= 0 && nc < n && dist[nr][nc] == -1) {
                    dist[nr][nc] = dist[r][c] + 1;
                    max_dist = max(max_dist, dist[nr][nc]);
                    q.push({nr, nc});
                }
            }
        }

        return max_dist;
    }
};