class Solution {
public:
    vector<vector<int>> combinationSum3(int k, int n) {
        vector<vector<int>> res;
        vector<int> path;

        auto dfs = [&](auto& self, int start, int remaining) -> void {
            if (static_cast<int>(path.size()) == k) {
                if (remaining == 0) res.push_back(path);
                return;
            }
            for (int i = start; i <= 9; ++i) {
                if (i > remaining) break;
                path.push_back(i);
                self(self, i + 1, remaining - i);
                path.pop_back();
            }
        };

        dfs(dfs, 1, n);
        return res;
    }
};