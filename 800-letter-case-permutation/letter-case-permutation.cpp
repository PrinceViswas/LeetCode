class Solution {
public:
    vector<string> letterCasePermutation(string s) {
        vector<string> res;
        auto dfs = [&](auto& self, int idx) -> void {
            if (idx == static_cast<int>(s.size())) {
                res.push_back(s);
                return;
            }
            self(self, idx + 1);
            if (isalpha(static_cast<unsigned char>(s[idx]))) {
                s[idx] ^= 32;
                self(self, idx + 1);
                s[idx] ^= 32;
            }
        };
        dfs(dfs, 0);
        return res;
    }
};