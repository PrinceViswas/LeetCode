class Solution {
public:
    int minimumSum(vector<int>& nums) {
        int n = static_cast<int>(nums.size());
        vector<int> sufMin(n);
        sufMin[n - 1] = nums[n - 1];
        for (int i = n - 2; i >= 0; --i) {
            sufMin[i] = min(sufMin[i + 1], nums[i]);
        }

        int prefMin = nums[0];
        long long ans = LLONG_MAX;
        for (int j = 1; j < n - 1; ++j) {
            if (prefMin < nums[j] && sufMin[j + 1] < nums[j]) {
                ans = min(ans, static_cast<long long>(prefMin) + nums[j] + sufMin[j + 1]);
            }
            prefMin = min(prefMin, nums[j]);
        }
        return ans == LLONG_MAX ? -1 : static_cast<int>(ans);
    }
};