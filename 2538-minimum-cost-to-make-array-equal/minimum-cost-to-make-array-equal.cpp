class Solution {
public:
    long long minCost(vector<int>& nums, vector<int>& cost) {
        int n = static_cast<int>(nums.size());
        vector<pair<long long, long long>> arr(n);
        for (int i = 0; i < n; ++i) arr[i] = {nums[i], cost[i]};
        sort(arr.begin(), arr.end());

        vector<long long> prefCost(n + 1, 0), prefWeighted(n + 1, 0);
        for (int i = 0; i < n; ++i) {
            prefCost[i + 1] = prefCost[i] + arr[i].second;
            prefWeighted[i + 1] = prefWeighted[i] + arr[i].first * arr[i].second;
        }

        long long totalCost = prefCost[n];
        long long totalWeighted = prefWeighted[n];
        long long ans = LLONG_MAX;

        for (int i = 0; i < n; ++i) {
            long long x = arr[i].first;
            long long leftCost = x * prefCost[i] - prefWeighted[i];
            long long rightCost = (totalWeighted - prefWeighted[i + 1]) - x * (totalCost - prefCost[i + 1]);
            ans = min(ans, leftCost + rightCost);
        }
        return ans;
    }
};