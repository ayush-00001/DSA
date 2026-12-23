class Solution {
public:
    int eliminateMaximum(vector<int>& dist, vector<int>& speed) {
        int n = dist.size();
        vector<int> arrivalTime(n);
        
        for (int i = 0; i < n; ++i) {
            // Ceiling division: ceil(dist[i] / speed[i])
            arrivalTime[i] = (dist[i] + speed[i] - 1) / speed[i];
        }
        
        sort(arrivalTime.begin(), arrivalTime.end());
        
        for (int i = 0; i < n; ++i) {
            // If monster arrives at or before minute i, we lose
            if (arrivalTime[i] <= i) {
                return i;
            }
        }
        
        return n;
    }
};