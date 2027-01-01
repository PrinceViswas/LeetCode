class Solution {
public:
    int minimizeArrayValue(vector<int>& nums) {
        long long pref = 0, ans = 0;
        for (int i = 0; i < static_cast<int>(nums.size()); ++i) {
            pref += nums[i];
            long long avg = (pref + i) / (i + 1);
            ans = max(ans, avg);
        }
        return static_cast<int>(ans);
    }
};