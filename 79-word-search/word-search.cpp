class Solution {
public:
    bool exist(vector<vector<char>>& board, string word) {
        int m = static_cast<int>(board.size()), n = static_cast<int>(board[0].size());
        const int dirs[4][2] = {{1, 0}, {-1, 0}, {0, 1}, {0, -1}};

        auto dfs = [&](auto& self, int r, int c, int idx) -> bool {
            if (idx == static_cast<int>(word.size())) return true;
            if (r < 0 || r >= m || c < 0 || c >= n || board[r][c] != word[idx]) return false;

            char saved = board[r][c];
            board[r][c] = '#';
            for (auto& d : dirs) {
                if (self(self, r + d[0], c + d[1], idx + 1)) {
                    board[r][c] = saved;
                    return true;
                }
            }
            board[r][c] = saved;
            return false;
        };

        for (int r = 0; r < m; ++r) {
            for (int c = 0; c < n; ++c) {
                if (dfs(dfs, r, c, 0)) return true;
            }
        }
        return false;
    }
};