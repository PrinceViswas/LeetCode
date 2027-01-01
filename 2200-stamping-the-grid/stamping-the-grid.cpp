class Solution {
public:
    bool possibleToStamp(vector<vector<int>>& grid, int stampHeight, int stampWidth) {
        int m = static_cast<int>(grid.size());
        int n = static_cast<int>(grid[0].size());

        vector<vector<int>> pref(m + 1, vector<int>(n + 1, 0));
        for (int r = 0; r < m; ++r) {
            for (int c = 0; c < n; ++c) {
                pref[r + 1][c + 1] = grid[r][c] + pref[r][c + 1] + pref[r + 1][c] - pref[r][c];
            }
        }

        vector<vector<int>> diff(m + 2, vector<int>(n + 2, 0));
        for (int r = 0; r + stampHeight <= m; ++r) {
            for (int c = 0; c + stampWidth <= n; ++c) {
                int r2 = r + stampHeight;
                int c2 = c + stampWidth;
                int occupied = pref[r2][c2] - pref[r][c2] - pref[r2][c] + pref[r][c];
                if (occupied == 0) {
                    diff[r + 1][c + 1] += 1;
                    diff[r2 + 1][c + 1] -= 1;
                    diff[r + 1][c2 + 1] -= 1;
                    diff[r2 + 1][c2 + 1] += 1;
                }
            }
        }

        vector<vector<int>> cover(m + 1, vector<int>(n + 1, 0));
        for (int r = 1; r <= m; ++r) {
            for (int c = 1; c <= n; ++c) {
                cover[r][c] = diff[r][c] + cover[r - 1][c] + cover[r][c - 1] - cover[r - 1][c - 1];
                if (grid[r - 1][c - 1] == 0 && cover[r][c] == 0) {
                    return false;
                }
            }
        }
        return true;
    }
};