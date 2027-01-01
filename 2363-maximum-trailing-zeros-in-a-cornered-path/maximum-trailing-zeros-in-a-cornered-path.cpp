class Solution {
public:
    int maxTrailingZeros(vector<vector<int>>& grid) {
        int m = static_cast<int>(grid.size());
        int n = static_cast<int>(grid[0].size());

        auto countFactors = [](int x, int p) {
            int cnt = 0;
            while (x > 0 && x % p == 0) {
                ++cnt;
                x /= p;
            }
            return cnt;
        };

        vector<vector<pair<int, int>>> rowPref(m, vector<pair<int, int>>(n + 1, {0, 0}));
        vector<vector<pair<int, int>>> colPref(m + 1, vector<pair<int, int>>(n, {0, 0}));

        for (int r = 0; r < m; ++r) {
            for (int c = 0; c < n; ++c) {
                int t = countFactors(grid[r][c], 2);
                int f = countFactors(grid[r][c], 5);
                rowPref[r][c + 1] = {rowPref[r][c].first + t, rowPref[r][c].second + f};
                colPref[r + 1][c] = {colPref[r][c].first + t, colPref[r][c].second + f};
            }
        }

        int ans = 0;
        for (int r = 0; r < m; ++r) {
            for (int c = 0; c < n; ++c) {
                int tSelf = countFactors(grid[r][c], 2);
                int fSelf = countFactors(grid[r][c], 5);

                int upT = colPref[r + 1][c].first, upF = colPref[r + 1][c].second;
                int dnT = colPref[m][c].first - colPref[r][c].first;
                int dnF = colPref[m][c].second - colPref[r][c].second;

                int lfT = rowPref[r][c + 1].first, lfF = rowPref[r][c + 1].second;
                int rtT = rowPref[r][n].first - rowPref[r][c].first;
                int rtF = rowPref[r][n].second - rowPref[r][c].second;

                auto score = [&](int t, int f) {
                    return min(t - tSelf, f - fSelf);
                };

                ans = max({
                    ans,
                    score(upT + lfT, upF + lfF),
                    score(upT + rtT, upF + rtF),
                    score(dnT + lfT, dnF + lfF),
                    score(dnT + rtT, dnF + rtF)
                });
            }
        }
        return ans;
    }
};