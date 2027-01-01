class Solution {
public:
    double largestSumOfAverages(vector<int>& nums, int k) {
        int n = static_cast<int>(nums.size());
        vector<double> pref(n + 1, 0.0);
        for (int i = 0; i < n; ++i) {
            pref[i + 1] = pref[i] + nums[i];
        }

        const double NEG_INF = -1e18;
        vector<vector<double>> dp(n + 1, vector<double>(k + 1, NEG_INF));
        dp[0][0] = 0.0;

        for (int i = 1; i <= n; ++i) {
            for (int m = 1; m <= min(i, k); ++m) {
                for (int p = m - 1; p < i; ++p) {
                    if (dp[p][m - 1] == NEG_INF) continue;
                    double avg = (pref[i] - pref[p]) / (i - p);
                    dp[i][m] = max(dp[i][m], dp[p][m - 1] + avg);
                }
            }
        }

        double ans = NEG_INF;
        for (int m = 1; m <= k; ++m) {
            ans = max(ans, dp[n][m]);
        }
        return ans;
    }
};