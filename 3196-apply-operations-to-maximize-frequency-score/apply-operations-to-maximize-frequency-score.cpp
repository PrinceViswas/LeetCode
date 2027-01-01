class Solution {
public:
    int maxFrequencyScore(vector<int>& nums, long long k) {
        sort(nums.begin(), nums.end());
        int n = static_cast<int>(nums.size());
        vector<long long> pref(n + 1, 0);
        for (int i = 0; i < n; ++i) pref[i + 1] = pref[i] + nums[i];

        auto cost = [&](int l, int r) -> long long {
            int mid = l + (r - l) / 2;
            long long med = nums[mid];
            long long leftCost = med * (mid - l) - (pref[mid] - pref[l]);
            long long rightCost = (pref[r + 1] - pref[mid + 1]) - med * (r - mid);
            return leftCost + rightCost;
        };

        int ans = 1, left = 0;
        for (int right = 0; right < n; ++right) {
            while (left <= right && cost(left, right) > k) {
                ++left;
            }
            ans = max(ans, right - left + 1);
        }
        return ans;
    }
};