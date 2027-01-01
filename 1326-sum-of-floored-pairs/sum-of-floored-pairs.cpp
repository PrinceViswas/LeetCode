class Solution {
public:
    int sumOfFlooredPairs(vector<int>& nums) {
        const int MOD = 1'000'000'007;
        int maxVal = *max_element(nums.begin(), nums.end());
        vector<int> freq(maxVal + 1, 0);
        for (int x : nums) ++freq[x];

        vector<int> pref(maxVal + 1, 0);
        for (int i = 1; i <= maxVal; ++i) pref[i] = pref[i - 1] + freq[i];

        long long ans = 0;
        for (int y = 1; y <= maxVal; ++y) {
            if (freq[y] == 0) continue;
            long long sumForY = 0;
            for (int k = 1; k * y <= maxVal; ++k) {
                int lo = k * y - 1;
                int hi = min(maxVal, (k + 1) * y - 1);
                int cnt = pref[hi] - pref[lo];
                sumForY += static_cast<long long>(k) * cnt;
            }
            ans = (ans + (sumForY % MOD) * freq[y]) % MOD;
        }
        return static_cast<int>(ans);
    }
};