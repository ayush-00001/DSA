#include <vector>
#include <algorithm>
#include <utility>

using namespace std;

class SnapshotArray {
private:
    int current_snap_id;
    // Each index stores a history of {snap_id, value}
    vector<vector<pair<int, int>>> history;

public:
    SnapshotArray(int length) {
        current_snap_id = 0;
        history.resize(length);
        // Initialize every index with value 0 at snap_id 0
        for (int i = 0; i < length; ++i) {
            history[i].push_back({0, 0});
        }
    }
    
    void set(int index, int val) {
        // If we already modified this index during the current snap_id, 
        // just overwrite the latest entry instead of adding a duplicate.
        if (history[index].back().first == current_snap_id) {
            history[index].back().second = val;
        } else {
            history[index].push_back({current_snap_id, val});
        }
    }
    
    int snap() {
        return current_snap_id++;
    }
    
    int get(int index, int snap_id) {
        // Find the first element with a snap_id strictly greater than the target snap_id.
        // Using INT_MAX ensures we match based on snap_id regardless of the value.
        auto it = upper_bound(
            history[index].begin(), 
            history[index].end(), 
            make_pair(snap_id, INT_MAX)
        );
        
        // Step back one element to get the last update at or before snap_id
        return prev(it)->second;
    }
};