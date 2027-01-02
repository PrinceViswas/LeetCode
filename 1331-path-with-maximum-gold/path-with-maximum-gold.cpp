class Solution {
public:
    int getMaximumGold(vector<vector<int>>& grid) {
        int m = static_cast<int>(grid.size()), n = static_cast<int>(grid[0].size());
        const int dirs[4][2] = {{1, 0}, {-1, 0}, {0, 1}, {0, -1}};
        int best = 0;

        auto dfs = [&](auto& self, int r, int c) -> int {
            if (r < 0 || r >= m || c < 0 || c >= n || grid[r][c] == 0) return 0;
            int gold = grid[r][c];
            grid[r][c] = 0;
            int sub = 0;
            for (auto& d : dirs) {
                sub = max(sub, self(self, r + d[0], c + d[1]));
            }
            grid[r][c] = gold;
            return gold + sub;
        };

        for (int r = 0; r < m; ++r) {
            for (int c = 0; c < n; ++c) {
                if (grid[r][c] != 0) {
                    best = max(best, dfs(dfs, r, c));
                }
            }
        }
        return best;
    }
};