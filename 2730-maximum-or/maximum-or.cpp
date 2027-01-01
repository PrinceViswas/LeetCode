class Solution {
public:
    long long maximumOr(vector<int>& nums, int k) {
        int n = static_cast<int>(nums.size());
        vector<long long> pref(n + 1, 0), suf(n + 1, 0);
        for (int i = 0; i < n; ++i) pref[i + 1] = pref[i] | nums[i];
        for (int i = n - 1; i >= 0; --i) suf[i] = suf[i + 1] | nums[i];

        long long ans = 0;
        for (int i = 0; i < n; ++i) {
            long long shifted = static_cast<long long>(nums[i]) << k;
            ans = max(ans, pref[i] | shifted | suf[i + 1]);
        }
        return ans;
    }
};