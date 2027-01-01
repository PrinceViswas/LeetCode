class Solution {
public:
    bool canReach(string s, int minJump, int maxJump) {
        int n = static_cast<int>(s.size());
        if (s[n - 1] != '0') return false;

        vector<int> dp(n, 0), pref(n + 1, 0);
        dp[0] = 1;
        pref[1] = 1;

        for (int i = 1; i < n; ++i) {
            if (s[i] == '0') {
                int lo = max(0, i - maxJump);
                int hi = i - minJump;
                if (hi >= lo && pref[hi + 1] - pref[lo] > 0) {
                    dp[i] = 1;
                }
            }
            pref[i + 1] = pref[i] + dp[i];
        }
        return dp[n - 1] == 1;
    }
};