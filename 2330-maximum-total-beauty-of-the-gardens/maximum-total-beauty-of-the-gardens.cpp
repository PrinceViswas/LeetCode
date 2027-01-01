class Solution {
public:
    long long maximumBeauty(vector<int>& flowers, long long newFlowers, int target, int full, int partial) {
        sort(flowers.begin(), flowers.end());
        int n = static_cast<int>(flowers.size());

        int completeBase = 0;
        while (completeBase < n && flowers[completeBase] >= target) {
            // Wait: array is sorted ascending, so complete gardens are at the end.
            break;
        }
        int rem = n;
        while (rem > 0 && flowers[rem - 1] >= target) {
            --rem;
            ++completeBase;
        }
        if (rem == 0) {
            return static_cast<long long>(completeBase) * full;
        }

        vector<long long> pref(rem + 1, 0);
        for (int i = 0; i < rem; ++i) {
            pref[i + 1] = pref[i] + flowers[i];
        }

        long long ans = static_cast<long long>(completeBase) * full;
        long long usedForComplete = 0;

        for (int extraComplete = 0; extraComplete <= rem; ++extraComplete) {
            if (extraComplete > 0) {
                usedForComplete += max(0, target - flowers[rem - extraComplete]);
            }
            if (usedForComplete > newFlowers) break;

            long long budget = newFlowers - usedForComplete;
            int pool = rem - extraComplete;

            long long bestMin = 0;
            if (pool > 0) {
                long long lo = flowers[0], hi = target - 1;
                while (lo <= hi) {
                    long long mid = lo + (hi - lo) / 2;
                    int idx = static_cast<int>(upper_bound(flowers.begin(), flowers.begin() + pool, static_cast<int>(mid)) - flowers.begin());
                    long long cost = mid * idx - pref[idx];
                    if (cost <= budget) {
                        bestMin = mid;
                        lo = mid + 1;
                    } else {
                        hi = mid - 1;
                    }
                }
            }

            long long score = static_cast<long long>(completeBase + extraComplete) * full + bestMin * partial;
            ans = max(ans, score);
        }
        return ans;
    }
};