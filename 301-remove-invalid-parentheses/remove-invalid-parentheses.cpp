#include <string>
#include <vector>
using namespace std;

class Solution {
private:
    bool isValid(const string& str) {
        int balance = 0;
        for (char c : str) {
            if (c == '(') {
                balance++;
            } else if (c == ')') {
                if (balance == 0) return false;
                balance--;
            }
        }
        return balance == 0;
    }

    void dfs(const string& s, int start, int leftRem, int rightRem, vector<string>& ans) {
        if (leftRem == 0 && rightRem == 0) {
            if (isValid(s)) {
                ans.push_back(s);
            }
            return;
        }

        for (int i = start; i < static_cast<int>(s.size()); i++) {
            // Avoid duplicate branches when consecutive characters are identical
            if (i > start && s[i] == s[i - 1]) continue;

            // Prune if remaining characters cannot satisfy required removals
            if (leftRem + rightRem > static_cast<int>(s.size()) - i) return;

            if (leftRem > 0 && s[i] == '(') {
                string next = s.substr(0, i) + s.substr(i + 1);
                dfs(next, i, leftRem - 1, rightRem, ans);
            }
            if (rightRem > 0 && s[i] == ')') {
                string next = s.substr(0, i) + s.substr(i + 1);
                dfs(next, i, leftRem, rightRem - 1, ans);
            }
        }
    }

public:
    vector<string> removeInvalidParentheses(string s) {
        int leftRem = 0, rightRem = 0;
        for (char c : s) {
            if (c == '(') {
                leftRem++;
            } else if (c == ')') {
                if (leftRem > 0) {
                    leftRem--;
                } else {
                    rightRem++;
                }
            }
        }

        vector<string> ans;
        dfs(s, 0, leftRem, rightRem, ans);
        return ans;
    }
};