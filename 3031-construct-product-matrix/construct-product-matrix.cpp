class Solution {
public:
    vector<vector<int>> constructProductMatrix(vector<vector<int>>& grid) {
        const int MOD = 12345;
        int m = static_cast<int>(grid.size());
        int n = static_cast<int>(grid[0].size());
        int total = m * n;

        vector<int> pref(total + 1, 1), suf(total + 1, 1);
        for (int i = 0; i < total; ++i) {
            int val = grid[i / n][i % n] % MOD;
            pref[i + 1] = (pref[i] * val) % MOD;
        }
        for (int i = total - 1; i >= 0; --i) {
            int val = grid[i / n][i % n] % MOD;
            suf[i] = (suf[i + 1] * val) % MOD;
        }

        vector<vector<int>> ans(m, vector<int>(n, 0));
        for (int i = 0; i < total; ++i) {
            ans[i / n][i % n] = (pref[i] * suf[i + 1]) % MOD;
        }
        return ans;
    }
};