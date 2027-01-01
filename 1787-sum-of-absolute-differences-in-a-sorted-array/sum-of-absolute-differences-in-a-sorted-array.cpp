class Solution {
public:
    vector<int> getSumAbsoluteDifferences(vector<int>& nums) {
        int n = static_cast<int>(nums.size());
        long long total = 0;
        for (int x : nums) total += x;

        vector<int> ans(n, 0);
        long long prefix = 0;
        for (int i = 0; i < n; ++i) {
            long long left = static_cast<long long>(nums[i]) * i - prefix;
            long long right = (total - prefix - nums[i]) - static_cast<long long>(nums[i]) * (n - 1 - i);
            ans[i] = static_cast<int>(left + right);
            prefix += nums[i];
        }
        return ans;
    }
};