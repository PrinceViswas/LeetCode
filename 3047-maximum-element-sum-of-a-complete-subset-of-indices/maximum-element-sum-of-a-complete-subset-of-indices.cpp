class Solution {
public:
    long long maximumSum(vector<int>& nums) {
        int n = nums.size();
        unordered_map<long long, long long> groupSum;
        long long best = 0;

        for (int i = 1; i <= n; ++i) {
            int x = i;
            long long core = 1;
            for (int d = 2; d * d <= x; ++d) {
                int cnt = 0;
                while (x % d == 0) {
                    x /= d;
                    ++cnt;
                }
                if (cnt & 1) core *= d;
            }
            if (x > 1) core *= x;

            groupSum[core] += nums[i - 1];
            best = max(best, groupSum[core]);
        }
        return best;
    }
};