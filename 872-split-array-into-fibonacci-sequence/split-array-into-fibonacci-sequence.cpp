class Solution {
public:
    vector<int> splitIntoFibonacci(string num) {
        int n = static_cast<int>(num.size());
        vector<int> res;

        auto dfs = [&](auto& self, int idx, long long a, long long b) -> bool {
            if (idx == n) return res.size() >= 3;
            long long target = a + b;
            if (target > INT_MAX) return false;
            string s = to_string(target);
            if (num.compare(idx, s.size(), s) != 0) return false;
            res.push_back(static_cast<int>(target));
            if (self(self, idx + static_cast<int>(s.size()), b, target)) return true;
            res.pop_back();
            return false;
        };

        for (int i = 1; i <= min(10, n - 2); ++i) {
            if (num[0] == '0' && i > 1) break;
            long long a = stoll(num.substr(0, i));
            if (a > INT_MAX) break;

            for (int j = 1; i + j <= min(n - 1, i + 10); ++j) {
                if (num[i] == '0' && j > 1) break;
                long long b = stoll(num.substr(i, j));
                if (b > INT_MAX) break;

                res = {static_cast<int>(a), static_cast<int>(b)};
                if (dfs(dfs, i + j, a, b)) return res;
            }
        }
        return {};
    }
};