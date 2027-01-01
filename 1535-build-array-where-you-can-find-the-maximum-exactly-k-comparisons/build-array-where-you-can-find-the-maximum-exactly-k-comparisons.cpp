class Solution {
public:
    int numOfArrays(int n, int m, int k) {
        if (k <= 0 || k > n) return 0;

        const int MOD = 1'000'000'007;
        vector<vector<vector<long long>>> dp(
            n + 1, vector<vector<long long>>(m + 1, vector<long long>(k + 1, 0)));
        vector<vector<vector<long long>>> pref(
            n + 1, vector<vector<long long>>(m + 1, vector<long long>(k + 1, 0)));

        for (int maxVal = 1; maxVal <= m; ++maxVal) {
            dp[1][maxVal][1] = 1;
            pref[1][maxVal][1] = (pref[1][maxVal - 1][1] + 1) % MOD;
        }

        for (int i = 2; i <= n; ++i) {
            for (int maxVal = 1; maxVal <= m; ++maxVal) {
                for (int cost = 1; cost <= min(i, k); ++cost) {
                    long long ways = (dp[i - 1][maxVal][cost] * maxVal) % MOD;
                    ways = (ways + pref[i - 1][maxVal - 1][cost - 1]) % MOD;
                    dp[i][maxVal][cost] = ways;
                    pref[i][maxVal][cost] = (pref[i][maxVal - 1][cost] + ways) % MOD;
                }
            }
        }

        long long ans = 0;
        for (int maxVal = 1; maxVal <= m; ++maxVal) {
            ans = (ans + dp[n][maxVal][k]) % MOD;
        }
        return static_cast<int>(ans);
    }
};