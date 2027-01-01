class Solution {
public:
    int minOperations(vector<int>& nums, int x) {
        long long total = 0;
        for (int v : nums) total += v;
        long long target = total - x;
        if (target < 0) return -1;
        if (target == 0) return static_cast<int>(nums.size());

        int n = static_cast<int>(nums.size());
        long long sum = 0;
        int left = 0, bestLen = -1;

        for (int right = 0; right < n; ++right) {
            sum += nums[right];
            while (sum > target && left <= right) {
                sum -= nums[left++];
            }
            if (sum == target) {
                bestLen = max(bestLen, right - left + 1);
            }
        }
        return bestLen == -1 ? -1 : n - bestLen;
    }
};