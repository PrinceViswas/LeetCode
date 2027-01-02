class Solution {
public:
    int nextBeautifulNumber(int n) {
        vector<int> balanced;
        int cnt[10] = {0};

        auto dfs = [&](auto& self, int len, long long cur) -> void {
            if (cur > 1224444LL) return;
            if (len > 0) {
                bool ok = true;
                for (int d = 1; d <= 9; ++d) {
                    if (cnt[d] != 0 && cnt[d] != d) {
                        ok = false;
                        break;
                    }
                }
                if (ok) balanced.push_back(static_cast<int>(cur));
            }
            for (int d = 1; d <= 7; ++d) {
                if (cnt[d] < d) {
                    ++cnt[d];
                    self(self, len + 1, cur * 10 + d);
                    --cnt[d];
                }
            }
        };

        dfs(dfs, 0, 0);
        sort(balanced.begin(), balanced.end());
        auto it = upper_bound(balanced.begin(), balanced.end(), n);
        return *it;
    }
};