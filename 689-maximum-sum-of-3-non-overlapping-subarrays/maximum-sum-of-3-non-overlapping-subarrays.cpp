class Solution {
public:
    vector<int> maxSumOfThreeSubarrays(vector<int>& nums, int k) {
        int n = static_cast<int>(nums.size());
        int m = n - k + 1;
        vector<long long> win(m, 0);

        long long cur = 0;
        for (int i = 0; i < n; ++i) {
            cur += nums[i];
            if (i >= k) cur -= nums[i - k];
            if (i >= k - 1) win[i - k + 1] = cur;
        }

        vector<int> leftBest(m, 0);
        int best = 0;
        for (int i = 0; i < m; ++i) {
            if (win[i] > win[best]) best = i;
            leftBest[i] = best;
        }

        vector<int> rightBest(m, m - 1);
        best = m - 1;
        for (int i = m - 1; i >= 0; --i) {
            if (win[i] >= win[best]) best = i;
            rightBest[i] = best;
        }

        long long bestTotal = -1;
        vector<int> ans(3, 0);
        for (int mid = k; mid <= m - 1 - k; ++mid) {
            int l = leftBest[mid - k];
            int r = rightBest[mid + k];
            long long total = win[l] + win[mid] + win[r];
            if (total > bestTotal) {
                bestTotal = total;
                ans = {l, mid, r};
            }
        }
        return ans;
    }
};