class Solution {
public:
    int minimumLines(vector<vector<int>>& stockPrices) {
        int n = stockPrices.size();
        if (n <= 1) return 0;
        sort(stockPrices.begin(), stockPrices.end());

        int lines = 1;
        for (int i = 2; i < n; ++i) {
            long long x0 = stockPrices[i - 2][0], y0 = stockPrices[i - 2][1];
            long long x1 = stockPrices[i - 1][0], y1 = stockPrices[i - 1][1];
            long long x2 = stockPrices[i][0],     y2 = stockPrices[i][1];
            if ((y1 - y0) * (x2 - x1) != (y2 - y1) * (x1 - x0)) {
                ++lines;
            }
        }
        return lines;
    }
};