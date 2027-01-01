class Solution {
public:
    vector<bool> canMakePaliQueries(string s, vector<vector<int>>& queries) {
        int n = static_cast<int>(s.size());
        vector<array<int, 26>> pref(n + 1);
        pref[0].fill(0);
        for (int i = 0; i < n; ++i) {
            pref[i + 1] = pref[i];
            ++pref[i + 1][s[i] - 'a'];
        }

        vector<bool> ans;
        ans.reserve(queries.size());
        for (const auto& q : queries) {
            int l = q[0], r = q[1], k = q[2];
            int odd = 0;
            for (int c = 0; c < 26; ++c) {
                if ((pref[r + 1][c] - pref[l][c]) & 1) ++odd;
            }
            ans.push_back(odd / 2 <= k);
        }
        return ans;
    }
};