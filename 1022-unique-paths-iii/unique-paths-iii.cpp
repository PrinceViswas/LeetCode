class Solution {
public:
    int uniquePathsIII(vector<vector<int>>& grid) {
        int m = static_cast<int>(grid.size()), n = static_cast<int>(grid[0].size());
        int sr = 0, sc = 0, walkable = 1;
        for (int r = 0; r < m; ++r) {
            for (int c = 0; c < n; ++c) {
                if (grid[r][c] == 1) { sr = r; sc = c; }
                else if (grid[r][c] == 0) ++walkable;
            }
        }

        const int dirs[4][2] = {{1, 0}, {-1, 0}, {0, 1}, {0, -1}};
        int ans = 0;

        auto dfs = [&](auto& self, int r, int c, int remain) -> void {
            if (r < 0 || r >= m || c < 0 || c >= n || grid[r][c] == -1) return;
            if (grid[r][c] == 2) {
                if (remain == 0) ++ans;
                return;
            }
            int saved = grid[r][c];
            grid[r][c] = -1;
            for (auto& d : dirs) {
                self(self, r + d[0], c + d[1], remain - 1);
            }
            grid[r][c] = saved;
        };

        dfs(dfs, sr, sc, walkable);
        return ans;
    }
};