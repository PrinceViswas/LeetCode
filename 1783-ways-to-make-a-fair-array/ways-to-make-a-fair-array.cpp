class Solution {
public:
    int waysToMakeFair(vector<int>& nums) {
        int n = static_cast<int>(nums.size());
        long long totalEven = 0, totalOdd = 0;
        for (int i = 0; i < n; ++i) {
            if (i % 2 == 0) totalEven += nums[i];
            else totalOdd += nums[i];
        }

        long long leftEven = 0, leftOdd = 0;
        int ans = 0;
        for (int i = 0; i < n; ++i) {
            long long rightEven = totalEven - leftEven - (i % 2 == 0 ? nums[i] : 0);
            long long rightOdd = totalOdd - leftOdd - (i % 2 == 1 ? nums[i] : 0);
            if (leftEven + rightOdd == leftOdd + rightEven) {
                ++ans;
            }
            if (i % 2 == 0) leftEven += nums[i];
            else leftOdd += nums[i];
        }
        return ans;
    }
};