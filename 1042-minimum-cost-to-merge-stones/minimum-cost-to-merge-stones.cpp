class Solution {
public:
    int mergeStones(vector<int>& stones, int k) {
        int n = static_cast<int>(stones.size());
        if ((n - 1) % (k - 1) != 0) return -1;

        vector<int> pref(n + 1, 0);
        for (int i = 0; i < n; ++i) {
            pref[i + 1] = pref[i] + stones[i];
        }

        const int INF = 1e9;
        vector<vector<int>> dp(n, vector<int>(n, 0));

        for (int len = k; len <= n; ++len) {
            for (int l = 0; l + len <= n; ++l) {
                int r = l + len - 1;
                dp[l][r] = INF;
                for (int mid = l; mid < r; mid += k - 1) {
                    dp[l][r] = min(dp[l][r], dp[l][mid] + dp[mid + 1][r]);
                }
                if ((r - l) % (k - 1) == 0) {
                    dp[l][r] += pref[r + 1] - pref[l];
                }
            }
        }
        return dp[0][n - 1];
    }
};