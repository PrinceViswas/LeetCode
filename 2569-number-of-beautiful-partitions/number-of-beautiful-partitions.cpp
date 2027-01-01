class Solution {
    static bool isPrime(char c) {
        return c == '2' || c == '3' || c == '5' || c == '7';
    }

public:
    int beautifulPartitions(string s, int k, int minLength) {
        const long long MOD = 1'000'000'007;
        int n = static_cast<int>(s.size());
        if (k * minLength > n || !isPrime(s[0]) || isPrime(s[n - 1])) return 0;

        vector<long long> dp(n + 1, 0);
        for (int i = minLength; i <= n; ++i) {
            if (!isPrime(s[i - 1])) dp[i] = 1;
        }

        for (int p = 2; p <= k; ++p) {
            vector<long long> nextDp(n + 1, 0);
            long long pref = 0;
            for (int i = p * minLength; i <= n; ++i) {
                int cut = i - minLength;
                if (cut >= (p - 1) * minLength && isPrime(s[cut]) && !isPrime(s[cut - 1])) {
                    pref = (pref + dp[cut]) % MOD;
                }
                if (!isPrime(s[i - 1])) {
                    nextDp[i] = pref;
                }
            }
            dp.swap(nextDp);
        }
        return static_cast<int>(dp[n] % MOD);
    }
};