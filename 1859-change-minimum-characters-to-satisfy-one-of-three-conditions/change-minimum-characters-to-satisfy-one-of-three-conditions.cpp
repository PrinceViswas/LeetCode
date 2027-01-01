class Solution {
public:
    int minCharacters(string a, string b) {
        array<int, 26> cntA{}, cntB{};
        for (char c : a) ++cntA[c - 'a'];
        for (char c : b) ++cntB[c - 'a'];

        int n = static_cast<int>(a.size());
        int m = static_cast<int>(b.size());
        int ans = n + m;

        int prefA = 0, prefB = 0;
        for (int i = 0; i < 26; ++i) {
            // Condition 3: all chars equal to ('a' + i)
            ans = min(ans, (n - cntA[i]) + (m - cntB[i]));

            if (i > 0) {
                // Condition 1: every char in a < every char in b (threshold i)
                ans = min(ans, (n - prefA) + prefB);
                // Condition 2: every char in b < every char in a (threshold i)
                ans = min(ans, (m - prefB) + prefA);
            }
            prefA += cntA[i];
            prefB += cntB[i];
        }
        return ans;
    }
};