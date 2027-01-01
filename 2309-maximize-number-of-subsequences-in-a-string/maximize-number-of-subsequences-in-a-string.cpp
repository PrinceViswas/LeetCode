class Solution {
public:
    long long maximumSubsequenceCount(string text, string pattern) {
        char a = pattern[0], b = pattern[1];
        long long cntA = 0, cntB = 0, ans = 0;

        for (char c : text) {
            if (c == b) {
                ans += cntA;
                ++cntB;
            }
            if (c == a) {
                ++cntA;
            }
        }
        return ans + max(cntA, cntB);
    }
};