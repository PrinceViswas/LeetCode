class Solution {
public:
    vector<vector<string>> wordSquares(vector<string>& words) {
        int n = static_cast<int>(words.size());
        vector<bool> used(n, false);
        vector<string> cur(4);
        vector<vector<string>> res;

        auto dfs = [&](auto& self, int idx) -> void {
            if (idx == 4) {
                res.push_back(cur);
                return;
            }

            for (int i = 0; i < n; ++i) {
                if (used[i]) continue;
                const string& w = words[i];

                if (idx == 1) {
                    // left: left[0] == top[0]
                    if (w[0] != cur[0][0]) continue;
                } else if (idx == 2) {
                    // right: right[0] == top[3]
                    if (w[0] != cur[0][3]) continue;
                } else if (idx == 3) {
                    // bottom: bottom[0] == left[3] && bottom[3] == right[3]
                    if (w[0] != cur[1][3] || w[3] != cur[2][3]) continue;
                }

                used[i] = true;
                cur[idx] = w;
                self(self, idx + 1);
                used[i] = false;
            }
        };

        dfs(dfs, 0);
        sort(res.begin(), res.end());
        return res;
    }
};