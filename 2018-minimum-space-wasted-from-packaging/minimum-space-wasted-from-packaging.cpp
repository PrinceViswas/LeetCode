class Solution {
public:
    int minWastedSpace(vector<int>& packages, vector<vector<int>>& boxes) {
        const long long MOD = 1'000'000'007;
        sort(packages.begin(), packages.end());
        int n = static_cast<int>(packages.size());

        vector<long long> pref(n + 1, 0);
        for (int i = 0; i < n; ++i) pref[i + 1] = pref[i] + packages[i];

        long long best = LLONG_MAX;
        for (auto box : boxes) {
            sort(box.begin(), box.end());
            if (box.back() < packages.back()) continue;

            long long waste = 0;
            int prev = 0;
            for (int b : box) {
                int idx = static_cast<int>(upper_bound(packages.begin() + prev, packages.end(), b) - packages.begin());
                waste += static_cast<long long>(b) * (idx - prev) - (pref[idx] - pref[prev]);
                prev = idx;
                if (prev == n) break;
            }
            best = min(best, waste);
        }
        return best == LLONG_MAX ? -1 : static_cast<int>(best % MOD);
    }
};