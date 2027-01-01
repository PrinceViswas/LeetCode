class Solution {
public:
    int maxTotalFruits(vector<vector<int>>& fruits, int startPos, int k) {
        int n = static_cast<int>(fruits.size());
        vector<int> pos(n);
        vector<long long> pref(n + 1, 0);
        for (int i = 0; i < n; ++i) {
            pos[i] = fruits[i][0];
            pref[i + 1] = pref[i] + fruits[i][1];
        }

        auto minSteps = [&](int l, int r) -> long long {
            long long leftFirst = llabs(startPos - pos[l]) + (pos[r] - pos[l]);
            long long rightFirst = llabs(startPos - pos[r]) + (pos[r] - pos[l]);
            return min(leftFirst, rightFirst);
        };

        long long ans = 0;
        int left = 0;
        for (int right = 0; right < n; ++right) {
            while (left <= right && minSteps(left, right) > k) {
                ++left;
            }
            if (left <= right) {
                ans = max(ans, pref[right + 1] - pref[left]);
            }
        }
        return static_cast<int>(ans);
    }
};