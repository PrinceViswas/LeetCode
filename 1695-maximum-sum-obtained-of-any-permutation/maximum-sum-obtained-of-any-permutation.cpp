class Solution {
public:
    int maxSumRangeQuery(vector<int>& nums, vector<vector<int>>& requests) {
        const int MOD = 1'000'000'007;
        int n = static_cast<int>(nums.size());
        vector<long long> diff(n + 1, 0);

        for (const auto& r : requests) {
            ++diff[r[0]];
            --diff[r[1] + 1];
        }

        vector<long long> freq(n, 0);
        long long cur = 0;
        for (int i = 0; i < n; ++i) {
            cur += diff[i];
            freq[i] = cur;
        }

        sort(freq.begin(), freq.end());
        sort(nums.begin(), nums.end());

        long long ans = 0;
        for (int i = 0; i < n; ++i) {
            ans = (ans + freq[i] * nums[i]) % MOD;
        }
        return static_cast<int>(ans);
    }
};