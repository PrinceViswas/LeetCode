class Solution {
    static bool isVowel(char c) {
        return c == 'a' || c == 'e' || c == 'i' || c == 'o' || c == 'u';
    }

public:
    vector<int> vowelStrings(vector<string>& words, vector<vector<int>>& queries) {
        int n = static_cast<int>(words.size());
        vector<int> pref(n + 1, 0);
        for (int i = 0; i < n; ++i) {
            bool ok = isVowel(words[i].front()) && isVowel(words[i].back());
            pref[i + 1] = pref[i] + (ok ? 1 : 0);
        }

        vector<int> ans;
        ans.reserve(queries.size());
        for (const auto& q : queries) {
            ans.push_back(pref[q[1] + 1] - pref[q[0]]);
        }
        return ans;
    }
};