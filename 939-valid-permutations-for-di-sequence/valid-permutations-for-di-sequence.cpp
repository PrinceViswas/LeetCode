class Solution {
public:
    int numPermsDISequence(string s) {
        const int MOD = 1'000'000'007;
        int n = static_cast<int>(s.size());
        vector<long long> dp(n + 1, 1);

        for (int i = 0; i < n; ++i) {
            int len = n - i; // remaining elements after step i
            vector<long long> next(len, 0);
            if (s[i] == 'D') {
                long long suf = 0;
                for (int j = len - 1; j >= 0; --j) {
                    suf = (suf + dp[j + 1]) % MOD;
                    next[j] = suf;
                }
            } else {
                long long pref = 0;
                for (int j = 0; j < len; ++j) {
                    pref = (pref + dp[j]) % MOD;
                    next[j] = pref;
                }
            }
            dp.swap(next);
        }
        return static_cast<int>(dp[0] % MOD);
    }
};