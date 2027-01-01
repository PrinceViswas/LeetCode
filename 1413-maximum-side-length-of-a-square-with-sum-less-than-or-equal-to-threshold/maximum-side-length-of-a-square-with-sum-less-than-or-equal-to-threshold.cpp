class Solution {
public:
    int maxSideLength(vector<vector<int>>& mat, int threshold) {
        int m = static_cast<int>(mat.size());
        int n = static_cast<int>(mat[0].size());
        vector<vector<long long>> pref(m + 1, vector<long long>(n + 1, 0));

        for (int i = 0; i < m; ++i) {
            for (int j = 0; j < n; ++j) {
                pref[i + 1][j + 1] = mat[i][j]
                    + pref[i][j + 1]
                    + pref[i + 1][j]
                    - pref[i][j];
            }
        }

        auto hasSquare = [&](int len) -> bool {
            if (len == 0) return true;
            for (int i = len; i <= m; ++i) {
                for (int j = len; j <= n; ++j) {
                    long long sum = pref[i][j]
                        - pref[i - len][j]
                        - pref[i][j - len]
                        + pref[i - len][j - len];
                    if (sum <= threshold) return true;
                }
            }
            return false;
        };

        int lo = 0, hi = min(m, n), ans = 0;
        while (lo <= hi) {
            int mid = lo + (hi - lo) / 2;
            if (hasSquare(mid)) {
                ans = mid;
                lo = mid + 1;
            } else {
                hi = mid - 1;
            }
        }
        return ans;
    }
};