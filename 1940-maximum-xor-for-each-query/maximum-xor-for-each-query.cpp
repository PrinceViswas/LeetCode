class Solution {
public:
    vector<int> getMaximumXor(vector<int>& nums, int maximumBit) {
        int n = static_cast<int>(nums.size());
        int mask = (1 << maximumBit) - 1;
        int pref = 0;
        vector<int> ans(n, 0);

        for (int i = 0; i < n; ++i) {
            pref ^= nums[i];
            ans[n - 1 - i] = pref ^ mask;
        }
        return ans;
    }
};