class Solution {
public:
    int minMoves(vector<int>& nums, int k) {
        vector<long long> b;
        for (int i = 0; i < static_cast<int>(nums.size()); ++i) {
            if (nums[i] == 1) {
                b.push_back(i - static_cast<long long>(b.size()));
            }
        }

        int m = static_cast<int>(b.size());
        vector<long long> pref(m + 1, 0);
        for (int i = 0; i < m; ++i) {
            pref[i + 1] = pref[i] + b[i];
        }

        long long ans = LLONG_MAX;
        for (int i = 0; i + k <= m; ++i) {
            int mid = i + k / 2;
            long long med = b[mid];
            long long leftCost = med * (mid - i) - (pref[mid] - pref[i]);
            long long rightCost = (pref[i + k] - pref[mid + 1]) - med * (i + k - 1 - mid);
            ans = min(ans, leftCost + rightCost);
        }
        return static_cast<int>(ans);
    }
};