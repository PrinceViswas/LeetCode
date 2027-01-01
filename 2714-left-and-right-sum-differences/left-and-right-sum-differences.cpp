class Solution {
public:
    vector<int> leftRightDifference(vector<int>& nums) {
        int n = static_cast<int>(nums.size());
        long long total = 0;
        for (int x : nums) total += x;

        vector<int> ans(n, 0);
        long long left = 0;
        for (int i = 0; i < n; ++i) {
            long long right = total - left - nums[i];
            ans[i] = static_cast<int>(llabs(left - right));
            left += nums[i];
        }
        return ans;
    }
};