class Solution {
public:
    long long gridGame(vector<vector<int>>& grid) {
        int n = static_cast<int>(grid[0].size());
        vector<long long> topPref(n + 1, 0), botPref(n + 1, 0);
        for (int i = 0; i < n; ++i) {
            topPref[i + 1] = topPref[i] + grid[0][i];
            botPref[i + 1] = botPref[i] + grid[1][i];
        }

        long long ans = LLONG_MAX;
        for (int c = 0; c < n; ++c) {
            long long topRem = topPref[n] - topPref[c + 1];
            long long botRem = botPref[c];
            ans = min(ans, max(topRem, botRem));
        }
        return ans;
    }
};