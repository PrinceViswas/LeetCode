class Solution {
    static constexpr long long MOD = 1'000'000'007;

    long long modPow(long long base, long long exp) {
        long long res = 1;
        base %= MOD;
        while (exp > 0) {
            if (exp & 1) res = (res * base) % MOD;
            base = (base * base) % MOD;
            exp >>= 1;
        }
        return res;
    }

public:
    vector<int> productQueries(int n, vector<vector<int>>& queries) {
        vector<int> exps;
        for (int b = 0; b < 31; ++b) {
            if ((n >> b) & 1) exps.push_back(b);
        }

        int m = static_cast<int>(exps.size());
        vector<long long> pref(m + 1, 0);
        for (int i = 0; i < m; ++i) pref[i + 1] = pref[i] + exps[i];

        vector<int> ans;
        ans.reserve(queries.size());
        for (const auto& q : queries) {
            long long totalExp = pref[q[1] + 1] - pref[q[0]];
            ans.push_back(static_cast<int>(modPow(2, totalExp)));
        }
        return ans;
    }
};