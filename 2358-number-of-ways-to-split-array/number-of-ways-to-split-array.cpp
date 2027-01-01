class Solution {
public:
    int waysToSplitArray(vector<int>& nums) {
        long long total = 0;
        for (int x : nums) total += x;

        long long left = 0;
        int ans = 0;
        for (int i = 0; i + 1 < static_cast<int>(nums.size()); ++i) {
            left += nums[i];
            long long right = total - left;
            if (left >= right) ++ans;
        }
        return ans;
    }
};