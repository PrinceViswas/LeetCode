class Solution {
public:
    vector<int> countOfPairs(int n, int x, int y) {
        vector<int> ans(n, 0);
        for (int i = 1; i <= n; ++i) {
            for (int j = i + 1; j <= n; ++j) {
                int direct = j - i;
                int viaXY = abs(i - x) + 1 + abs(y - j);
                int viaYX = abs(i - y) + 1 + abs(x - j);
                int dist = min({direct, viaXY, viaYX});
                ans[dist - 1] += 2; // (i, j) and (j, i)
            }
        }
        return ans;
    }
};