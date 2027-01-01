class Solution {
public:
    int splitArray(vector<int>& nums, int k) {
        long long lo = 0, hi = 0;
        for (int x : nums) {
            lo = max<long long>(lo, x);
            hi += x;
        }

        auto canSplit = [&](long long maxSum) -> bool {
            int splits = 1;
            long long cur = 0;
            for (int x : nums) {
                if (cur + x > maxSum) {
                    ++splits;
                    cur = x;
                    if (splits > k) return false;
                } else {
                    cur += x;
                }
            }
            return true;
        };

        long long ans = hi;
        while (lo <= hi) {
            long long mid = lo + (hi - lo) / 2;
            if (canSplit(mid)) {
                ans = mid;
                hi = mid - 1;
            } else {
                lo = mid + 1;
            }
        }
        return static_cast<int>(ans);
    }
};