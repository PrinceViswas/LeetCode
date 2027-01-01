class Solution {
public:
    int largestMagicSquare(vector<vector<int>>& grid) {
        int m = static_cast<int>(grid.size());
        int n = static_cast<int>(grid[0].size());

        vector<vector<long long>> rowPref(m, vector<long long>(n + 1, 0));
        vector<vector<long long>> colPref(m + 1, vector<long long>(n, 0));
        vector<vector<long long>> diag1(m + 1, vector<long long>(n + 1, 0));
        vector<vector<long long>> diag2(m + 1, vector<long long>(n + 2, 0));

        for (int r = 0; r < m; ++r) {
            for (int c = 0; c < n; ++c) {
                rowPref[r][c + 1] = rowPref[r][c] + grid[r][c];
                colPref[r + 1][c] = colPref[r][c] + grid[r][c];
                diag1[r + 1][c + 1] = diag1[r][c] + grid[r][c];
                diag2[r + 1][c] = diag2[r][c + 1] + grid[r][c];
            }
        }

        for (int k = min(m, n); k >= 2; --k) {
            for (int r = 0; r + k <= m; ++r) {
                for (int c = 0; c + k <= n; ++c) {
                    long long target = rowPref[r][c + k] - rowPref[r][c];
                    bool ok = true;

                    for (int i = 0; i < k && ok; ++i) {
                        if (rowPref[r + i][c + k] - rowPref[r + i][c] != target) ok = false;
                        if (colPref[r + k][c + i] - colPref[r][c + i] != target) ok = false;
                    }
                    if (!ok) continue;

                    long long d1 = diag1[r + k][c + k] - diag1[r][c];
                    long long d2 = diag2[r + k][c] - diag2[r][c + k];
                    if (d1 == target && d2 == target) return k;
                }
            }
        }
        return 1;
    }
};