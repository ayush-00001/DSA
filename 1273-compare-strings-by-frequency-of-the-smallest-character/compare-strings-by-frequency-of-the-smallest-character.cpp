class Solution {
private:
    int f(const string& s) {
        char min_ch = 'z' + 1;
        int freq = 0;
        for (char ch : s) {
            if (ch < min_ch) {
                min_ch = ch;
                freq = 1;
            } else if (ch == min_ch) {
                ++freq;
            }
        }
        return freq;
    }

public:
    vector<int> numSmallerByFrequency(vector<string>& queries, vector<string>& words) {
        vector<int> word_freq;
        word_freq.reserve(words.size());
        for (const string& w : words) {
            word_freq.push_back(f(w));
        }
        sort(word_freq.begin(), word_freq.end());

        vector<int> ans;
        ans.reserve(queries.size());
        int n = static_cast<int>(word_freq.size());

        for (const string& q : queries) {
            int target = f(q);
            auto it = upper_bound(word_freq.begin(), word_freq.end(), target);
            int greater_count = static_cast<int>(word_freq.end() - it);
            ans.push_back(greater_count);
        }

        return ans;
    }
};