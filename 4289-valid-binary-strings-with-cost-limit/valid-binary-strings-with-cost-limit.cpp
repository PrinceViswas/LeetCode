class Solution {
public:
    vector<string> generateValidStrings(int n, int k) {
        vector<string> res;
        string cur;

        auto dfs = [&](auto& self, int idx, int cost) -> void {
            if (idx == n) {
                res.push_back(cur);
                return;
            }

            // Option 1: place '0' (cost unchanged)
            cur.push_back('0');
            self(self, idx + 1, cost);
            cur.pop_back();

            // Option 2: place '1' if no adjacent '1' and cost + idx <= k
            if ((cur.empty() || cur.back() != '1') && cost + idx <= k) {
                cur.push_back('1');
                self(self, idx + 1, cost + idx);
                cur.pop_back();
            }
        };

        dfs(dfs, 0, 0);
        return res;
    }
};