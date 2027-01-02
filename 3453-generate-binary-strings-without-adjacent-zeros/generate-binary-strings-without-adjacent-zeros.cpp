class Solution {
public:
    vector<string> validStrings(int n) {
        vector<string> res;
        string cur;

        auto dfs = [&](auto& self) -> void {
            if (static_cast<int>(cur.size()) == n) {
                res.push_back(cur);
                return;
            }

            // Can always append '1'
            cur.push_back('1');
            self(self);
            cur.pop_back();

            // Can append '0' only if previous char is not '0'
            if (cur.empty() || cur.back() != '0') {
                cur.push_back('0');
                self(self);
                cur.pop_back();
            }
        };

        dfs(dfs);
        return res;
    }
};