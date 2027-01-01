class Solution {
public:
    int maxValidSplits(vector<int>& nums) {
        int n = static_cast<int>(nums.size());
        if (n <= 1) return 0;

        int LOG = 32 - __builtin_clz(n);
        vector<vector<int>> st(LOG, vector<int>(n));
        st[0] = nums;
        for (int k = 1; k < LOG; ++k) {
            for (int i = 0; i + (1 << k) <= n; ++i) {
                st[k][i] = std::gcd(st[k - 1][i], st[k - 1][i + (1 << (k - 1))]);
            }
        }
        auto rangeGcd = [&](int l, int r) -> int {
            if (l > r) return 0;
            int k = 31 - __builtin_clz(r - l + 1);
            return std::gcd(st[k][l], st[k][r - (1 << k) + 1]);
        };

        vector<int> pref(n), suf(n);
        pref[0] = nums[0];
        for (int i = 1; i < n; ++i) pref[i] = std::gcd(pref[i - 1], nums[i]);
        suf[n - 1] = nums[n - 1];
        for (int i = n - 2; i >= 0; --i) suf[i] = std::gcd(suf[i + 1], nums[i]);

        // 0 removals baseline
        int ans = 0;
        for (int i = 0; i < n - 1; ++i) {
            if (pref[i] == suf[i + 1]) ++ans;
        }

        // Helper to count valid splits after removing remIdx using O(m log V) run-jumps
        auto countAfterRemove = [&](int remIdx) -> int {
            int m = n - 1;
            if (m < 2) return 0;

            auto arrRangeGcd = [&](int l, int r) -> int {
                if (l > r) return 0;
                if (r < remIdx) return rangeGcd(l, r);
                if (l >= remIdx) return rangeGcd(l + 1, r + 1);
                int g1 = rangeGcd(l, remIdx - 1);
                int g2 = rangeGcd(remIdx + 1, r + 1);
                return (g1 == 0) ? g2 : (g2 == 0 ? g1 : std::gcd(g1, g2));
            };

            // Build prefix & suffix GCDs of arr in O(m log V) via binary-search jumps
            vector<int> p(m), sArr(m);
            int cur = 0, idx = 0;
            while (idx < m) {
                int g = (idx == 0) ? arrRangeGcd(0, 0) : std::gcd(cur, arrRangeGcd(idx, idx));
                int lo = idx, hi = m - 1, best = idx;
                while (lo <= hi) {
                    int mid = (lo + hi) / 2;
                    if (arrRangeGcd(0, mid) == g) {
                        best = mid;
                        lo = mid + 1;
                    } else {
                        hi = mid - 1;
                    }
                }
                for (int k = idx; k <= best; ++k) p[k] = g;
                cur = g;
                idx = best + 1;
            }

            cur = 0;
            idx = m - 1;
            while (idx >= 0) {
                int g = arrRangeGcd(idx, m - 1);
                int lo = 0, hi = idx, best = idx;
                while (lo <= hi) {
                    int mid = (lo + hi) / 2;
                    if (arrRangeGcd(mid, m - 1) == g) {
                        best = mid;
                        hi = mid - 1;
                    } else {
                        lo = mid + 1;
                    }
                }
                for (int k = best; k <= idx; ++k) sArr[k] = g;
                cur = g;
                idx = best - 1;
            }

            int valid = 0;
            for (int i = 0; i < m - 1; ++i) {
                if (p[i] == sArr[i + 1]) ++valid;
            }
            return valid;
        };

        // Candidate removals: boundaries + indices where pref/suf change + neighbors
        vector<int> candidates;
        candidates.reserve(n);
        for (int j = 0; j < n; ++j) {
            if (j == 0 || j == n - 1 || pref[j] != pref[j - 1] || suf[j] != suf[j + 1]) {
                candidates.push_back(j);
            }
        }
        // If all elements are identical (or almost all), still check a few interior samples
        if (candidates.empty()) candidates.push_back(0);

        for (int j : candidates) {
            ans = max(ans, countAfterRemove(j));
        }

        return ans;
    }
};