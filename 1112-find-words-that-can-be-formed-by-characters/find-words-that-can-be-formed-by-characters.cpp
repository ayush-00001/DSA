#include <array>
#include <string>
#include <vector>

using namespace std;

class Solution {
public:
    int countCharacters(vector<string>& words, string chars) {
        array<int, 26> base_freq{};
        for (char c : chars) {
            base_freq[c - 'a']++;
        }

        int total_length = 0;

        for (const string& word : words) {
            array<int, 26> word_freq{};
            bool can_form = true;

            for (char c : word) {
                int idx = c - 'a';
                word_freq[idx]++;
                if (word_freq[idx] > base_freq[idx]) {
                    can_form = false;
                    break;
                }
            }

            if (can_form) {
                total_length += static_cast<int>(word.size());
            }
        }

        return total_length;
    }
};