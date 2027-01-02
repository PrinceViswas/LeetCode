class Solution {
public:
    int maxLength(vector<string>& arr) {
        vector<pair<int, int>> items; // {bitmask, length}
        for (const string& s : arr) {
            int mask = 0;
            bool ok = true;
            for (char c : s) {
                int bit = 1 << (c - 'a');
                if (mask & bit) {
                    ok = false;
                    break;
                }
                mask |= bit;
            }
            if (ok) items.push_back({mask, static_cast<int>(s.size())});
        }

        int best = 0;
        auto dfs = [&](auto& self, int idx, int mask, int len) -> void {
            best = max(best, len);
            for (int i = idx; i < static_cast<int>(items.size()); ++i) {
                if ((mask & items[i].first) == 0) {
                    self(self, i + 1, mask | items[i].first, len + items[i].second);
                }
            }
        };

        dfs(dfs, 0, 0, 0);
        return best;
    }
};