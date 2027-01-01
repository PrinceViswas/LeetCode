class Solution {
public:
    long long maximumStrength(vector<int>& nums, int k) {
        int n = static_cast<int>(nums.size());
        constexpr long long NEG_INF = LLONG_MIN / 4;

        // prev[j][0] = dp[i+1][j][0], prev[j][1] = dp[i+1][j][1]
        vector<array<long long, 2>> prev(k + 1, {NEG_INF, NEG_INF});
        prev[0][0] = 0;

        for (int i = n - 1; i >= 0; --i) {
            vector<array<long long, 2>> cur(k + 1, {NEG_INF, NEG_INF});
            cur[0][0] = 0;

            long long x = nums[i];
            for (int j = 1; j <= k; ++j) {
                long long sign = (j % 2 == 1) ? j : -j;
                long long bestNext = max(prev[j - 1][0], prev[j][1]);
                if (bestNext > NEG_INF / 2) {
                    cur[j][1] = x * sign + bestNext;
                }
                cur[j][0] = max(prev[j][0], cur[j][1]);
            }
            prev.swap(cur);
        }

        return prev[k][0];
    }
};