class Solution {
public:
    vector<int> numsSameConsecDiff(int n, int k) {
        vector<int> res;
        auto dfs = [&](auto& self, int len, int cur) -> void {
            if (len == n) {
                res.push_back(cur);
                return;
            }
            int last = cur % 10;
            if (last + k <= 9) {
                self(self, len + 1, cur * 10 + last + k);
            }
            if (k != 0 && last - k >= 0) {
                self(self, len + 1, cur * 10 + last - k);
            }
        };
        for (int d = 1; d <= 9; ++d) {
            dfs(dfs, 1, d);
        }
        return res;
    }
};