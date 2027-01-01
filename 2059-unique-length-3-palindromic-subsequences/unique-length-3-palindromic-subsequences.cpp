class Solution {
public:
    int countPalindromicSubsequence(string s) {
        int n = static_cast<int>(s.size());
        array<int, 26> first, last;
        first.fill(n);
        last.fill(-1);

        for (int i = 0; i < n; ++i) {
            int c = s[i] - 'a';
            first[c] = min(first[c], i);
            last[c] = max(last[c], i);
        }

        int ans = 0;
        for (int c = 0; c < 26; ++c) {
            if (first[c] + 1 >= last[c]) continue;
            uint32_t mask = 0;
            for (int i = first[c] + 1; i < last[c]; ++i) {
                mask |= (1U << (s[i] - 'a'));
            }
            ans += __builtin_popcount(mask);
        }
        return ans;
    }
};