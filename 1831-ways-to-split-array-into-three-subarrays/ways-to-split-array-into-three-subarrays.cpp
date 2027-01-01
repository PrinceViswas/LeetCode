class Solution {
public:
    int waysToSplit(vector<int>& nums) {
        const int MOD = 1'000'000'007;
        int n = static_cast<int>(nums.size());
        vector<long long> pref(n + 1, 0);
        for (int i = 0; i < n; ++i) {
            pref[i + 1] = pref[i] + nums[i];
        }

        long long total = pref[n];
        long long ans = 0;

        for (int i = 1; i <= n - 2; ++i) {
            long long left = pref[i];
            if (left * 3 > total) break;

            auto loIt = lower_bound(pref.begin() + i + 1, pref.end() - 1, left * 2);
            long long maxMid = (total + left) / 2;
            auto hiIt = upper_bound(pref.begin() + i + 1, pref.end() - 1, maxMid);

            if (hiIt > loIt) {
                ans = (ans + (hiIt - loIt)) % MOD;
            }
        }
        return static_cast<int>(ans);
    }
};