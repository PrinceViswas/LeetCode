class Solution {
public:
    long long numberOfWays(string s) {
        long long zeros = 0, ones = 0;
        long long zeroOne = 0, oneZero = 0;
        long long ans = 0;

        for (char c : s) {
            if (c == '0') {
                ans += oneZero;
                zeroOne += ones;
                ++zeros;
            } else {
                ans += zeroOne;
                oneZero += zeros;
                ++ones;
            }
        }
        return ans;
    }
};