class Solution {
public:
    int maximumRows(vector<vector<int>>& matrix, int numSelect) {
        int m = static_cast<int>(matrix.size()), n = static_cast<int>(matrix[0].size());
        vector<int> row_mask(m, 0);
        for (int r = 0; r < m; ++r) {
            for (int c = 0; c < n; ++c) {
                if (matrix[r][c]) row_mask[r] |= (1 << c);
            }
        }

        int best = 0;
        auto dfs = [&](auto& self, int col, int rem, int mask) -> void {
            if (rem == 0) {
                int covered = 0;
                for (int rm : row_mask) {
                    if ((rm & mask) == rm) ++covered;
                }
                best = max(best, covered);
                return;
            }
            if (col == n || n - col < rem) return;
            // Pick col
            self(self, col + 1, rem - 1, mask | (1 << col));
            // Skip col
            self(self, col + 1, rem, mask);
        };

        dfs(dfs, 0, numSelect, 0);
        return best;
    }
};