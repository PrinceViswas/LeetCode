class Solution {
public:
    int longestSubarray(vector<int>& nums, int k) {
        int n = static_cast<int>(nums.size());
        int mx = *max_element(nums.begin(), nums.end());

        vector<int> spf(mx + 1, 0);
        for (int i = 2; i <= mx; ++i) {
            if (spf[i] == 0) {
                for (int j = i; j <= mx; j += i) {
                    if (spf[j] == 0) spf[j] = i;
                }
            }
        }

        vector<vector<int>> factors(n);
        for (int i = 0; i < n; ++i) {
            int x = nums[i];
            while (x > 1) {
                int p = spf[x];
                factors[i].push_back(p);
                while (x % p == 0) x /= p;
            }
        }

        vector<int> freq(mx + 1, 0);
        int distinct = 0;
        int left = 0;
        int best = 0;

        for (int right = 0; right < n; ++right) {
            for (int p : factors[right]) {
                if (freq[p]++ == 0) ++distinct;
            }

            while (distinct > k && left <= right) {
                for (int p : factors[left]) {
                    if (--freq[p] == 0) --distinct;
                }
                ++left;
            }

            if (distinct <= k) {
                best = max(best, right - left + 1);
            }
        }

        return best;
    }
};