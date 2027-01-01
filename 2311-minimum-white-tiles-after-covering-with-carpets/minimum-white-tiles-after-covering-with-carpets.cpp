class Solution {
public:
    int minimumWhiteTiles(string floor, int numCarpets, int carpetLen) {
        int n = static_cast<int>(floor.size());
        if (static_cast<long long>(numCarpets) * carpetLen >= n) return 0;

        vector<vector<int>> dp(n + 1, vector<int>(numCarpets + 1, 0));
        for (int i = 1; i <= n; ++i) {
            dp[i][0] = dp[i - 1][0] + (floor[i - 1] == '1' ? 1 : 0);
        }

        for (int k = 1; k <= numCarpets; ++k) {
            for (int i = 1; i <= n; ++i) {
                int leave = dp[i - 1][k] + (floor[i - 1] == '1' ? 1 : 0);
                int prev = max(0, i - carpetLen);
                int cover = dp[prev][k - 1];
                dp[i][k] = min(leave, cover);
            }
        }
        return dp[n][numCarpets];
    }
};