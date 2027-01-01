class Solution {
public:
    int sumOddLengthSubarrays(vector<int>& nums) {
        int n = static_cast<int>(nums.size());
        long long ans = 0;
        for (int i = 0; i < n; ++i) {
            long long totalSubs = static_cast<long long>(i + 1) * (n - i);
            long long oddSubs = (totalSubs + 1) / 2;
            ans += oddSubs * nums[i];
        }
        return static_cast<int>(ans);
    }
};