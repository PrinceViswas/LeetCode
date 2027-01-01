class Solution {
public:
    int countSubmatrices(vector<vector<int>>& grid, int k) {
        int m = static_cast<int>(grid.size());
        int n = static_cast<int>(grid[0].size());
        vector<vector<long long>> pref(m + 1, vector<long long>(n + 1, 0));
        int ans = 0;

        for (int r = 0; r < m; ++r) {
            for (int c = 0; c < n; ++c) {
                pref[r + 1][c + 1] = grid[r][c] + pref[r][c + 1] + pref[r + 1][c] - pref[r][c];
                if (pref[r + 1][c + 1] <= k) ++ans;
            }
        }
        return ans;
    }
};