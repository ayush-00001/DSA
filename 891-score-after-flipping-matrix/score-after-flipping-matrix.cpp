#include <vector>
#include <algorithm>

using namespace std;

class Solution {
public:
    int matrixScore(vector<vector<int>>& grid) {
        int m = grid.size();
        int n = grid[0].size();
        
        // After ensuring every row starts with 1 (MSB), column 0 contributes m * 2^(n - 1).
        int score = m * (1 << (n - 1));
        
        // Evaluate each remaining column j from 1 to n - 1
        for (int j = 1; j < n; ++j) {
            int ones = 0;
            for (int i = 0; i < m; ++i) {
                // If grid[i][0] == 0, row i was flipped; if grid[i][0] == 1, it wasn't.
                // Either way, the bit after row flipping becomes 1 iff grid[i][j] == grid[i][0].
                if (grid[i][j] == grid[i][0]) {
                    ++ones;
                }
            }
            
            // Flip column j if doing so increases the count of 1s beyond 'ones'
            int maxOnes = max(ones, m - ones);
            score += maxOnes * (1 << (n - 1 - j));
        }
        
        return score;
    }
};