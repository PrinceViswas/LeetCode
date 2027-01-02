class Solution {
public:
    string smallestNumber(string pattern) {
        int n = static_cast<int>(pattern.size());
        string cur;
        bool used[10] = {false};

        auto dfs = [&](auto& self, int idx) -> bool {
            if (idx == n + 1) return true;
            for (char d = '1'; d <= '9'; ++d) {
                if (used[d - '0']) continue;
                if (idx > 0) {
                    if (pattern[idx - 1] == 'I' && cur.back() >= d) continue;
                    if (pattern[idx - 1] == 'D' && cur.back() <= d) continue;
                }
                used[d - '0'] = true;
                cur.push_back(d);
                if (self(self, idx + 1)) return true;
                cur.pop_back();
                used[d - '0'] = false;
            }
            return false;
        };

        dfs(dfs, 0);
        return cur;
    }
};