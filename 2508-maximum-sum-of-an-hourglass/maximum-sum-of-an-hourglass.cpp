class Solution {
public:
    int maxSum(vector<vector<int>>& grid) {
        int m = static_cast<int>(grid.size());
        int n = static_cast<int>(grid[0].size());
        vector<vector<long long>> pref(m + 1, vector<long long>(n + 1, 0));

        for (int r = 0; r < m; ++r) {
            for (int c = 0; c < n; ++c) {
                pref[r + 1][c + 1] = grid[r][c] + pref[r][c + 1] + pref[r + 1][c] - pref[r][c];
            }
        }

        long long ans = LLONG_MIN;
        for (int r = 0; r + 2 < m; ++r) {
            for (int c = 0; c + 2 < n; ++c) {
                long long box = pref[r + 3][c + 3] - pref[r][c + 3] - pref[r + 3][c] + pref[r][c];
                long long glass = box - grid[r + 1][c] - grid[r + 1][c + 2];
                ans = max(ans, glass);
            }
        }
        return static_cast<int>(ans);
    }
};