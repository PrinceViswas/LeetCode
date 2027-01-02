class Solution {
public:
    int findTargetSumWays(vector<int>& nums, int target) {
        int total = accumulate(nums.begin(), nums.end(), 0);
        if (total < abs(target) || (total + target) % 2 != 0) {
            return 0;
        }

        int subset_sum = (total + target) / 2;
        vector<int> dp(subset_sum + 1, 0);
        dp[0] = 1;

        for (int num : nums) {
            for (int s = subset_sum; s >= num; --s) {
                dp[s] += dp[s - num];
            }
        }

        return dp[subset_sum];
    }
};