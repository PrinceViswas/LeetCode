class Solution {
public:
    int minSpaceWastedKResizing(vector<int>& nums, int k) {
        int n = static_cast<int>(nums.size());
        vector<long long> pref(n + 1, 0);
        for (int i = 0; i < n; ++i) pref[i + 1] = pref[i] + nums[i];

        const long long INF = 1e18;
        vector<vector<long long>> dp(n + 1, vector<long long>(k + 1, INF));

        int curMax = 0;
        for (int i = 1; i <= n; ++i) {
            curMax = max(curMax, nums[i - 1]);
            dp[i][0] = static_cast<long long>(curMax) * i - pref[i];
        }

        for (int r = 1; r <= k; ++r) {
            for (int i = 1; i <= n; ++i) {
                int segMax = 0;
                for (int j = i; j >= 1; --j) {
                    segMax = max(segMax, nums[j - 1]);
                    long long waste = static_cast<long long>(segMax) * (i - j + 1) - (pref[i] - pref[j - 1]);
                    if (dp[j - 1][r - 1] < INF) {
                        dp[i][r] = min(dp[i][r], dp[j - 1][r - 1] + waste);
                    }
                }
            }
        }
        return static_cast<int>(dp[n][k]);
    }
};