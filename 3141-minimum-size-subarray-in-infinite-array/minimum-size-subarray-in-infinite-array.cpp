class Solution {
public:
    int minSizeSubarray(vector<int>& nums, int target) {
        int n = static_cast<int>(nums.size());
        long long total = 0;
        for (int x : nums) total += x;

        long long full = target / total;
        long long rem = target % total;
        if (rem == 0) return static_cast<int>(full * n);

        long long sum = 0;
        int left = 0, best = INT_MAX;
        for (int right = 0; right < 2 * n; ++right) {
            sum += nums[right % n];
            while (sum > rem && left <= right) {
                sum -= nums[left % n];
                ++left;
            }
            if (sum == rem) {
                best = min(best, right - left + 1);
            }
        }
        return best == INT_MAX ? -1 : static_cast<int>(full * n + best);
    }
};