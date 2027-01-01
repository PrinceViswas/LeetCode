class Solution {
public:
    int sumOfPower(vector<int>& nums) {
        const long long MOD = 1'000'000'007;
        sort(nums.begin(), nums.end());

        long long ans = 0;
        long long minSum = 0; // sum of (min of subset) * 2^(i - j - 1) for j < i
        for (int x : nums) {
            long long val = x % MOD;
            long long totalMin = (minSum + val) % MOD;
            long long sq = (val * val) % MOD;
            ans = (ans + sq * totalMin) % MOD;
            minSum = (minSum * 2 + val) % MOD;
        }
        return static_cast<int>(ans);
    }
};