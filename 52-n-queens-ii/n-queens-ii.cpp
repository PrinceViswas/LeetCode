class Solution {
public:
    int totalNQueens(int n) {
        int count = 0;
        vector<bool> cols(n, false), diag1(2 * n - 1, false), diag2(2 * n - 1, false);

        auto dfs = [&](auto& self, int row) -> void {
            if (row == n) {
                ++count;
                return;
            }
            for (int col = 0; col < n; ++col) {
                int d1 = row - col + n - 1;
                int d2 = row + col;
                if (cols[col] || diag1[d1] || diag2[d2]) continue;
                cols[col] = diag1[d1] = diag2[d2] = true;
                self(self, row + 1);
                cols[col] = diag1[d1] = diag2[d2] = false;
            }
        };

        dfs(dfs, 0);
        return count;
    }
};