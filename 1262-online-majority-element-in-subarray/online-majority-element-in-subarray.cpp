#include <algorithm>
#include <utility>
#include <vector>

using namespace std;

class MajorityChecker {
private:
    struct Node {
        int cand = -1;
        int cnt = 0;
    };

    int n;
    vector<int> arr;
    vector<Node> tree;
    vector<vector<int>> pos;

    Node mergeNodes(const Node& a, const Node& b) const {
        if (a.cand == b.cand) {
            return {a.cand, a.cnt + b.cnt};
        }
        if (a.cnt >= b.cnt) {
            return {a.cand, a.cnt - b.cnt};
        }
        return {b.cand, b.cnt - a.cnt};
    }

    void build(int idx, int l, int r) {
        if (l == r) {
            tree[idx] = {arr[l], 1};
            return;
        }
        int mid = l + (r - l) / 2;
        build(idx * 2, l, mid);
        build(idx * 2 + 1, mid + 1, r);
        tree[idx] = mergeNodes(tree[idx * 2], tree[idx * 2 + 1]);
    }

    Node queryTree(int idx, int l, int r, int ql, int qr) const {
        if (ql <= l && r <= qr) {
            return tree[idx];
        }
        int mid = l + (r - l) / 2;
        if (qr <= mid) {
            return queryTree(idx * 2, l, mid, ql, qr);
        }
        if (ql > mid) {
            return queryTree(idx * 2 + 1, mid + 1, r, ql, qr);
        }
        return mergeNodes(
            queryTree(idx * 2, l, mid, ql, mid),
            queryTree(idx * 2 + 1, mid + 1, r, mid + 1, qr)
        );
    }

    int countOccurrences(int val, int left, int right) const {
        if (val < 0 || val >= static_cast<int>(pos.size()) || pos[val].empty()) {
            return 0;
        }
        const auto& vec = pos[val];
        auto it_low = lower_bound(vec.begin(), vec.end(), left);
        auto it_high = upper_bound(vec.begin(), vec.end(), right);
        return static_cast<int>(it_high - it_low);
    }

public:
    MajorityChecker(vector<int>& arr) : n(static_cast<int>(arr.size())), arr(arr) {
        tree.assign(4 * n + 4, Node{});
        int max_val = *max_element(arr.begin(), arr.end());
        pos.assign(max_val + 1, {});
        for (int i = 0; i < n; ++i) {
            pos[arr[i]].push_back(i);
        }
        if (n > 0) {
            build(1, 0, n - 1);
        }
    }

    int query(int left, int right, int threshold) {
        Node res = queryTree(1, 0, n - 1, left, right);
        if (res.cand != -1 && countOccurrences(res.cand, left, right) >= threshold) {
            return res.cand;
        }
        return -1;
    }
};