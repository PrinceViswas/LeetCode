class Solution {
public:
    string getHappyString(int n, int k) {
        string cur, ans;
        int count = 0;

        auto dfs = [&](auto& self) -> void {
            if (!ans.empty()) return;
            if (static_cast<int>(cur.size()) == n) {
                ++count;
                if (count == k) ans = cur;
                return;
            }
            for (char c : {'a', 'b', 'c'}) {
                if (!cur.empty() && cur.back() == c) continue;
                cur.push_back(c);
                self(self);
                cur.pop_back();
            }
        };

        dfs(dfs);
        return ans;
    }
};