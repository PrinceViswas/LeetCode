class Solution {
public:
    int numberOfCombinations(string num) {
        const int MOD = 1'000'000'007;
        int n = static_cast<int>(num.size());
        if (num[0] == '0') return 0;

        vector<vector<int>> lcp(n + 1, vector<int>(n + 1, 0));
        for (int i = n - 1; i >= 0; --i) {
            for (int j = n - 1; j >= 0; --j) {
                if (num[i] == num[j]) {
                    lcp[i][j] = lcp[i + 1][j + 1] + 1;
                }
            }
        }

        auto leq = [&](int i, int j, int len) -> bool {
            int k = lcp[i][j];
            if (k >= len) return true;
            return num[i + k] < num[j + k];
        };

        // dp[end][len]: ways to parse num[0..end-1] with last piece of length `len`
        // pref[end][len]: sum of dp[end][1..len]
        vector<vector<long long>> dp(n + 1, vector<long long>(n + 1, 0));
        vector<vector<long long>> pref(n + 1, vector<long long>(n + 1, 0));

        for (int end = 1; end <= n; ++end) {
            for (int len = 1; len <= end; ++len) {
                int start = end - len;
                long long ways = 0;

                if (num[start] != '0') {
                    if (start == 0) {
                        ways = 1;
                    } else {
                        int prevEnd = start;
                        int maxPrevLen = min(len - 1, prevEnd);
                        if (maxPrevLen > 0) {
                            ways = (ways + pref[prevEnd][maxPrevLen]) % MOD;
                        }
                        if (prevEnd >= len && leq(prevEnd - len, start, len)) {
                            ways = (ways + dp[prevEnd][len]) % MOD;
                        }
                    }
                }

                dp[end][len] = ways;
                pref[end][len] = (pref[end][len - 1] + ways) % MOD;
            }
        }

        return static_cast<int>(pref[n][n] % MOD);
    }
};