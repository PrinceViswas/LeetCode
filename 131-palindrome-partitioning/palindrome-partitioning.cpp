class Solution {
public:
    vector<vector<string>> partition(string s) {
        int n = static_cast<int>(s.size());
        vector<vector<bool>> is_pal(n, vector<bool>(n, false));
        for (int len = 1; len <= n; ++len) {
            for (int i = 0; i + len <= n; ++i) {
                int j = i + len - 1;
                is_pal[i][j] = (s[i] == s[j]) && (len <= 2 || is_pal[i + 1][j - 1]);
            }
        }

        vector<vector<string>> res;
        vector<string> path;

        auto dfs = [&](auto& self, int start) -> void {
            if (start == n) {
                res.push_back(path);
                return;
            }
            for (int end = start; end < n; ++end) {
                if (!is_pal[start][end]) continue;
                path.push_back(s.substr(start, end - start + 1));
                self(self, end + 1);
                path.pop_back();
            }
        };

        dfs(dfs, 0);
        return res;
    }
};