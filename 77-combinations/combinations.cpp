class Solution {
public:
    vector<vector<int>> combine(int n, int k) {
        vector<vector<int>> res;
        vector<int> path;

        auto dfs = [&](auto& self, int start) -> void {
            if (static_cast<int>(path.size()) == k) {
                res.push_back(path);
                return;
            }
            int limit = n - (k - static_cast<int>(path.size())) + 1;
            for (int i = start; i <= limit; ++i) {
                path.push_back(i);
                self(self, i + 1);
                path.pop_back();
            }
        };

        dfs(dfs, 1);
        return res;
    }
};