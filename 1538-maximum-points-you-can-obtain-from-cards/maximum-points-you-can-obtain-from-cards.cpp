class Solution {
public:
    int maxScore(vector<int>& cardPoints, int k) {
        int n = static_cast<int>(cardPoints.size());
        long long total = 0;
        for (int x : cardPoints) total += x;
        if (k >= n) return static_cast<int>(total);

        int winLen = n - k;
        long long cur = 0;
        for (int i = 0; i < winLen; ++i) cur += cardPoints[i];
        long long minSub = cur;

        for (int i = winLen; i < n; ++i) {
            cur += cardPoints[i] - cardPoints[i - winLen];
            minSub = min(minSub, cur);
        }
        return static_cast<int>(total - minSub);
    }
};