#include <algorithm>
using namespace std;

/**
 * Definition for a binary tree node.
 * struct TreeNode {
 *     int val;
 *     TreeNode *left;
 *     TreeNode *right;
 *     TreeNode() : val(0), left(nullptr), right(nullptr) {}
 *     TreeNode(int x) : val(x), left(nullptr), right(nullptr) {}
 *     TreeNode(int x, TreeNode *left, TreeNode *right) : val(x), left(left), right(right) {}
 * };
 */
class Solution {
private:
    int leftCount = 0;
    int rightCount = 0;

    int countSubtree(TreeNode* node, int x) {
        if (!node) return 0;

        int l = countSubtree(node->left, x);
        int r = countSubtree(node->right, x);

        if (node->val == x) {
            leftCount = l;
            rightCount = r;
        }

        return 1 + l + r;
    }

public:
    bool btreeGameWinningMove(TreeNode* root, int n, int x) {
        countSubtree(root, x);

        int parentSideCount = n - 1 - leftCount - rightCount;
        int bestRegion = max({leftCount, rightCount, parentSideCount});

        return bestRegion > n / 2;
    }
};