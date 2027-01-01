class Solution {
public:
    int waysToPartition(vector<int>& nums, int k) {
        int n = static_cast<int>(nums.size());
        vector<long long> pref(n + 1, 0);
        for (int i = 0; i < n; ++i) pref[i + 1] = pref[i] + nums[i];
        long long total = pref[n];

        unordered_map<long long, int> leftMap, rightMap;
        for (int i = 1; i < n; ++i) {
            ++rightMap[pref[i]];
        }

        long long ans = 0;
        if (total % 2 == 0) {
            ans = rightMap[total / 2];
        }

        for (int j = 0; j < n; ++j) {
            long long delta = static_cast<long long>(k) - nums[j];
            long long newTotal = total + delta;
            if (newTotal % 2 == 0) {
                long long target = newTotal / 2;
                long long ways = leftMap[target] + rightMap[target - delta];
                ans = max(ans, ways);
            }
            if (j + 1 < n) {
                long long p = pref[j + 1];
                --rightMap[p];
                ++leftMap[p];
            }
        }
        return static_cast<int>(ans);
    }
};