class Solution {
    static int tz(int x) {
        return x == 0 ? 0 : __builtin_ctz(x);
    }

public:
    long long maxGCDScore(vector<int>& nums, int k) {
        int n = nums.size();
        long long best = 0;

        for (int i = 0; i < n; ++i) {
            long long g = 0;
            int minTz = INT_MAX, minCnt = 0;
            for (int j = i; j < n; ++j) {
                g = (j == i) ? nums[j] : std::gcd(g, (long long)nums[j]);
                int t = tz(nums[j]);
                if (t < minTz) {
                    minTz = t;
                    minCnt = 1;
                } else if (t == minTz) {
                    ++minCnt;
                }
                long long len = j - i + 1;
                long long score = g * len;
                if (minCnt <= k) {
                    score = max(score, (g * 2) * len);
                }
                best = max(best, score);
            }
        }
        return best;
    }
};