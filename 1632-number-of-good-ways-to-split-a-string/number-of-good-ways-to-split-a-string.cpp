class Solution {
public:
    int numSplits(string s) {
        int n = static_cast<int>(s.size());
        array<int, 26> rightFreq{}, leftFreq{};
        int rightDistinct = 0, leftDistinct = 0;

        for (char c : s) {
            if (++rightFreq[c - 'a'] == 1) ++rightDistinct;
        }

        int ans = 0;
        for (int i = 0; i < n - 1; ++i) {
            int idx = s[i] - 'a';
            if (++leftFreq[idx] == 1) ++leftDistinct;
            if (--rightFreq[idx] == 0) --rightDistinct;
            if (leftDistinct == rightDistinct) ++ans;
        }
        return ans;
    }
};