class Solution {
public:
    int maximumGood(vector<vector<int>>& statements) {
        int n = static_cast<int>(statements.size());
        int best = 0;

        auto is_valid = [&](int mask) -> bool {
            for (int i = 0; i < n; ++i) {
                if (!((mask >> i) & 1)) continue;
                for (int j = 0; j < n; ++j) {
                    int st = statements[i][j];
                    if (st == 2) continue;
                    int j_good = (mask >> j) & 1;
                    if (st != j_good) return false;
                }
            }
            return true;
        };

        auto dfs = [&](auto& self, int idx, int mask, int good_cnt) -> void {
            if (good_cnt + (n - idx) <= best) return;
            if (idx == n) {
                if (is_valid(mask)) best = max(best, good_cnt);
                return;
            }
            self(self, idx + 1, mask | (1 << idx), good_cnt + 1);
            self(self, idx + 1, mask, good_cnt);
        };

        dfs(dfs, 0, 0, 0);
        return best;
    }
};