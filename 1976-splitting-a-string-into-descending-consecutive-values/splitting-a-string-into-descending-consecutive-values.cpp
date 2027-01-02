class Solution {
public:
    bool splitString(string s) {
        int n = static_cast<int>(s.size());

        auto dfs = [&](auto& self, int idx, unsigned long long prev, int count) -> bool {
            if (idx == n) return count >= 2;
            unsigned long long cur = 0;
            for (int i = idx; i < n; ++i) {
                cur = cur * 10 + static_cast<unsigned long long>(s[i] - '0');
                if (cur > ULLONG_MAX / 10) break;
                if (prev == 0 && count == 0) {
                    if (self(self, i + 1, cur, count + 1)) return true;
                } else if (cur + 1 == prev) {
                    if (self(self, i + 1, cur, count + 1)) return true;
                } else if (cur >= prev) {
                    break;
                }
            }
            return false;
        };

        // Handle leading zeros in first segment explicitly so "00" isn't treated as 0
        unsigned long long first = 0;
        for (int i = 0; i < n - 1; ++i) {
            first = first * 10 + static_cast<unsigned long long>(s[i] - '0');
            if (dfs(dfs, i + 1, first, 1)) return true;
        }
        return false;
    }
};