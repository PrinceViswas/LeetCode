class Solution {
public:
    int findMaximumLength(vector<int>& nums) {
        int n = static_cast<int>(nums.size());
        vector<long long> pref(n + 1, 0);
        for (int i = 0; i < n; ++i) {
            pref[i + 1] = pref[i] + nums[i];
        }

        vector<int> dp(n + 1, 0);
        vector<long long> lastSum(n + 1, 0);
        // Monotonic queue of indices j ordered by (pref[j] + lastSum[j])
        vector<pair<long long, int>> q;
        q.reserve(n + 1);
        q.push_back({0, 0});

        int ptr = 0;
        for (int i = 1; i <= n; ++i) {
            while (ptr + 1 < static_cast<int>(q.size()) && q[ptr + 1].first <= pref[i]) {
                ++ptr;
            }
            int j = q[ptr].second;
            dp[i] = dp[j] + 1;
            lastSum[i] = pref[i] - pref[j];

            long long key = pref[i] + lastSum[i];
            while (!q.empty() && q.back().first >= key) {
                q.pop_back();
            }
            q.push_back({key, i});
            if (ptr >= static_cast<int>(q.size())) {
                ptr = static_cast<int>(q.size()) - 1;
            }
        }

        return dp[n];
    }
};