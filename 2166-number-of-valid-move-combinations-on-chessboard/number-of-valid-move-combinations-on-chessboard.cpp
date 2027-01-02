class Solution {
public:
    int countCombinations(vector<string>& pieces, vector<vector<int>>& positions) {
        int k = static_cast<int>(pieces.size());
        struct Move { int r, c, dr, dc, steps; };
        vector<vector<Move>> options(k);

        auto add_dirs = [&](int idx, const vector<pair<int, int>>& dirs) {
            int r = positions[idx][0], c = positions[idx][1];
            options[idx].push_back({r, c, 0, 0, 0});
            for (auto [dr, dc] : dirs) {
                for (int s = 1; s < 8; ++s) {
                    int nr = r + dr * s, nc = c + dc * s;
                    if (nr < 1 || nr > 8 || nc < 1 || nc > 8) break;
                    options[idx].push_back({nr, nc, dr, dc, s});
                }
            }
        };

        for (int i = 0; i < k; ++i) {
            if (pieces[i] == "rook") add_dirs(i, {{1,0},{-1,0},{0,1},{0,-1}});
            else if (pieces[i] == "bishop") add_dirs(i, {{1,1},{1,-1},{-1,1},{-1,-1}});
            else add_dirs(i, {{1,0},{-1,0},{0,1},{0,-1},{1,1},{1,-1},{-1,1},{-1,-1}});
        }

        vector<Move> chosen(k);
        int ans = 0;

        auto valid_collision = [&]() -> bool {
            for (int t = 1; t < 8; ++t) {
                for (int i = 0; i < k; ++i) {
                    int ri = positions[i][0] + chosen[i].dr * min(t, chosen[i].steps);
                    int ci = positions[i][1] + chosen[i].dc * min(t, chosen[i].steps);
                    for (int j = i + 1; j < k; ++j) {
                        int rj = positions[j][0] + chosen[j].dr * min(t, chosen[j].steps);
                        int cj = positions[j][1] + chosen[j].dc * min(t, chosen[j].steps);
                        if (ri == rj && ci == cj) return false;
                    }
                }
            }
            return true;
        };

        auto dfs = [&](auto& self, int idx) -> void {
            if (idx == k) {
                if (valid_collision()) ++ans;
                return;
            }
            for (const auto& m : options[idx]) {
                chosen[idx] = m;
                self(self, idx + 1);
            }
        };

        dfs(dfs, 0);
        return ans;
    }
};