class Solution {
public:
    vector<int> getBiggestThree(vector<vector<int>>& grid) {
        int m = static_cast<int>(grid.size());
        int n = static_cast<int>(grid[0].size());

        vector<vector<int>> d1(m + 1, vector<int>(n + 1, 0));
        vector<vector<int>> d2(m + 1, vector<int>(n + 2, 0));
        for (int r = 0; r < m; ++r) {
            for (int c = 0; c < n; ++c) {
                d1[r + 1][c + 1] = d1[r][c] + grid[r][c];
                d2[r + 1][c] = d2[r][c + 1] + grid[r][c];
            }
        }

        auto sumD1 = [&](int r1, int c1, int r2, int c2) {
            return d1[r2 + 1][c2 + 1] - d1[r1][c1];
        };
        auto sumD2 = [&](int r1, int c1, int r2, int c2) {
            return d2[r2 + 1][c2] - d2[r1][c1 + 1];
        };

        set<int> top;
        auto pushVal = [&](int v) {
            top.insert(v);
            if (top.size() > 3) top.erase(top.begin());
        };

        for (int r = 0; r < m; ++r) {
            for (int c = 0; c < n; ++c) {
                pushVal(grid[r][c]);
                for (int k = 1; r - k >= 0 && r + k < m && c - k >= 0 && c + k < n; ++k) {
                    int s = sumD1(r - k, c, r, c + k)
                          + sumD1(r, c - k, r + k, c)
                          + sumD2(r - k, c, r, c - k)
                          + sumD2(r, c + k, r + k, c)
                          - grid[r - k][c] - grid[r + k][c] - grid[r][c - k] - grid[r][c + k];
                    pushVal(s);
                }
            }
        }

        return vector<int>(top.rbegin(), top.rend());
    }
};