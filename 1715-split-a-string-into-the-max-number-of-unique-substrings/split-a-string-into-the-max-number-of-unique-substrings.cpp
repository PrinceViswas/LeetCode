class Solution {
public:
    int maxUniqueSplit(string s) {
        unordered_set<string> seen;
        int best = 0;

        auto dfs = [&](auto& self, int start) -> void {
            int n = static_cast<int>(s.size());
            if (static_cast<int>(seen.size()) + (n - start) <= best) return;
            if (start == n) {
                best = max(best, static_cast<int>(seen.size()));
                return;
            }
            for (int end = start; end < n; ++end) {
                string sub = s.substr(start, end - start + 1);
                if (seen.insert(sub).second) {
                    self(self, end + 1);
                    seen.erase(sub);
                }
            }
        };

        dfs(dfs, 0);
        return best;
    }
};