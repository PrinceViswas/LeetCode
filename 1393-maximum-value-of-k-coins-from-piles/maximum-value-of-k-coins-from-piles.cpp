class Solution {
public:
    int maxValueOfCoins(vector<vector<int>>& piles, int k) {
        vector<int> dp(k + 1, 0);

        for (const auto& pile : piles) {
            int m = min(static_cast<int>(pile.size()), k);
            vector<int> pref(m + 1, 0);
            for (int i = 0; i < m; ++i) {
                pref[i + 1] = pref[i] + pile[i];
            }

            for (int j = k; j >= 1; --j) {
                int limit = min(j, m);
                for (int x = 1; x <= limit; ++x) {
                    dp[j] = max(dp[j], dp[j - x] + pref[x]);
                }
            }
        }
        return dp[k];
    }
};