class Solution {
public:
    long long maxPower(vector<int>& stations, int r, int k) {
        int n = static_cast<int>(stations.size());
        vector<long long> pref(n + 1, 0);
        for (int i = 0; i < n; ++i) pref[i + 1] = pref[i] + stations[i];

        vector<long long> base(n, 0);
        long long minBase = LLONG_MAX;
        for (int i = 0; i < n; ++i) {
            int lo = max(0, i - r);
            int hi = min(n - 1, i + r);
            base[i] = pref[hi + 1] - pref[lo];
            minBase = min(minBase, base[i]);
        }

        auto can = [&](long long target) -> bool {
            long long used = 0;
            vector<long long> diff(n + 1, 0);
            long long add = 0;

            for (int i = 0; i < n; ++i) {
                add += diff[i];
                long long cur = base[i] + add;
                if (cur < target) {
                    long long need = target - cur;
                    used += need;
                    if (used > k) return false;
                    add += need;
                    int endIdx = min(n, i + 2 * r + 1);
                    diff[endIdx] -= need;
                }
            }
            return true;
        };

        long long lo = minBase, hi = minBase + k + 1, ans = minBase;
        while (lo <= hi) {
            long long mid = lo + (hi - lo) / 2;
            if (can(mid)) {
                ans = mid;
                lo = mid + 1;
            } else {
                hi = mid - 1;
            }
        }
        return ans;
    }
};