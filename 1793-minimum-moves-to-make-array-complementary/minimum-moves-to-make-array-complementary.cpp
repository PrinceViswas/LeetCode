class Solution {
public:
    int minMoves(vector<int>& nums, int limit) {
        int n = static_cast<int>(nums.size());
        vector<int> diff(2 * limit + 2, 0);

        for (int i = 0; i < n / 2; ++i) {
            int a = nums[i];
            int b = nums[n - 1 - i];
            if (a > b) swap(a, b);

            diff[2] += 2;
            diff[2 * limit + 1] -= 2;

            diff[1 + a] -= 1;
            diff[limit + b + 1] += 1;

            diff[a + b] -= 1;
            diff[a + b + 1] += 1;
        }

        int cur = 0, ans = INT_MAX;
        for (int target = 2; target <= 2 * limit; ++target) {
            cur += diff[target];
            ans = min(ans, cur);
        }
        return ans;
    }
};