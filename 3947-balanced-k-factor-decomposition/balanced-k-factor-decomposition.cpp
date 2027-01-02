class Solution {
public:
    vector<int> minDifference(int n, int k) {
        vector<int> divs;
        for (int d = 1; d * d <= n; ++d) {
            if (n % d == 0) {
                divs.push_back(d);
                if (d * d != n) divs.push_back(n / d);
            }
        }
        sort(divs.begin(), divs.end());

        int best_diff = INT_MAX;
        vector<int> best_path;
        vector<int> path;

        auto dfs = [&](auto& self, int start, long long prod) -> void {
            int rem = k - static_cast<int>(path.size());
            if (rem == 1) {
                long long last = n / prod;
                if (n % prod != 0 || last < 1) return;
                if (!path.empty() && last < path.back()) return;

                int mn = path.empty() ? static_cast<int>(last) : min(path.front(), static_cast<int>(last));
                int mx = path.empty() ? static_cast<int>(last) : max(path.back(), static_cast<int>(last));
                int diff = mx - mn;
                if (diff < best_diff) {
                    best_diff = diff;
                    best_path = path;
                    best_path.push_back(static_cast<int>(last));
                }
                return;
            }

            if (!path.empty() && path.back() - path.front() >= best_diff) return;

            for (int i = start; i < static_cast<int>(divs.size()); ++i) {
                long long d = divs[i];
                if (prod * d > n) break;
                if (n % (prod * d) != 0) continue;

                path.push_back(static_cast<int>(d));
                self(self, i, prod * d);
                path.pop_back();
            }
        };

        dfs(dfs, 0, 1);
        return best_path;
    }
};