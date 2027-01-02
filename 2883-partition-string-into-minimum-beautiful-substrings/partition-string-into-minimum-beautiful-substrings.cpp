class Solution {
public:
    bool isPowerOf5(long long val) {
        if (val <= 0) return false;
        while (val % 5 == 0) val /= 5;
        return val == 1;
    }

    int minimumBeautifulSubstrings(string s) {
        int n = static_cast<int>(s.size());
        int best = n + 1;

        auto dfs = [&](auto& self, int start, int parts) -> void {
            if (parts >= best) return;
            if (start == n) {
                best = min(best, parts);
                return;
            }
            if (s[start] == '0') return;

            long long val = 0;
            for (int end = start; end < n; ++end) {
                val = (val << 1) | (s[end] - '0');
                if (isPowerOf5(val)) {
                    self(self, end + 1, parts + 1);
                }
            }
        };

        dfs(dfs, 0, 0);
        return best > n ? -1 : best;
    }
};