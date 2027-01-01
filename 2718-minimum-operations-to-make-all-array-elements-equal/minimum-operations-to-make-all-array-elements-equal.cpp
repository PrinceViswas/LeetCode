class Solution {
public:
    vector<long long> minOperations(vector<int>& nums, vector<int>& queries) {
        sort(nums.begin(), nums.end());
        int n = static_cast<int>(nums.size());
        vector<long long> pref(n + 1, 0);
        for (int i = 0; i < n; ++i) pref[i + 1] = pref[i] + nums[i];

        vector<long long> ans;
        ans.reserve(queries.size());
        for (long long q : queries) {
            int idx = static_cast<int>(lower_bound(nums.begin(), nums.end(), q) - nums.begin());
            long long leftCost = q * idx - pref[idx];
            long long rightCost = (pref[n] - pref[idx]) - q * (n - idx);
            ans.push_back(leftCost + rightCost);
        }
        return ans;
    }
};