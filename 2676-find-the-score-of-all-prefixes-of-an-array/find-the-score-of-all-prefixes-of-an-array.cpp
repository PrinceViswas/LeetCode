class Solution {
public:
    vector<long long> findPrefixScore(vector<int>& nums) {
        int n = static_cast<int>(nums.size());
        vector<long long> ans(n, 0);
        long long maxVal = 0, score = 0;
        for (int i = 0; i < n; ++i) {
            maxVal = max(maxVal, static_cast<long long>(nums[i]));
            score += nums[i] + maxVal;
            ans[i] = score;
        }
        return ans;
    }
};