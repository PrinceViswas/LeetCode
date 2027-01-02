class Solution {
public:
    vector<int> constructDistancedSequence(int n) {
        int len = 2 * n - 1;
        vector<int> ans(len, 0);
        vector<bool> used(n + 1, false);

        auto dfs = [&](auto& self, int idx) -> bool {
            while (idx < len && ans[idx] != 0) ++idx;
            if (idx == len) return true;

            for (int num = n; num >= 1; --num) {
                if (used[num]) continue;
                if (num == 1) {
                    ans[idx] = 1;
                    used[1] = true;
                    if (self(self, idx + 1)) return true;
                    ans[idx] = 0;
                    used[1] = false;
                } else {
                    int j = idx + num;
                    if (j < len && ans[j] == 0) {
                        ans[idx] = ans[j] = num;
                        used[num] = true;
                        if (self(self, idx + 1)) return true;
                        ans[idx] = ans[j] = 0;
                        used[num] = false;
                    }
                }
            }
            return false;
        };

        dfs(dfs, 0);
        return ans;
    }
};