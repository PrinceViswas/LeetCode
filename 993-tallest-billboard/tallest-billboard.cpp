class Solution {
public:
    int tallestBillboard(vector<int>& rods) {
        unordered_map<int, int> dp;
        dp[0] = 0;

        for (int r : rods) {
            unordered_map<int, int> cur = dp;
            for (const auto& [diff, left] : dp) {
                // 1. Add rod to the left support
                cur[diff + r] = max(cur[diff + r], left + r);

                // 2. Add rod to the right support
                cur[diff - r] = max(cur[diff - r], left);
            }
            dp = move(cur);
        }

        return dp[0];
    }
};