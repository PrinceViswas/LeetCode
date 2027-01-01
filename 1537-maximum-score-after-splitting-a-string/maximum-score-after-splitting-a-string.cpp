class Solution {
public:
    int maxScore(string s) {
        int totalOnes = 0;
        for (char c : s) {
            if (c == '1') ++totalOnes;
        }

        int zeros = 0, onesLeft = 0, ans = 0;
        for (int i = 0; i < static_cast<int>(s.size()) - 1; ++i) {
            if (s[i] == '0') ++zeros;
            else ++onesLeft;
            int onesRight = totalOnes - onesLeft;
            ans = max(ans, zeros + onesRight);
        }
        return ans;
    }
};