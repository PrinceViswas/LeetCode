class Solution {
public:
    int maximumPopulation(vector<vector<int>>& logs) {
        vector<int> diff(102, 0); // offset by 1950
        for (const auto& log : logs) {
            ++diff[log[0] - 1950];
            --diff[log[1] - 1950];
        }

        int cur = 0, bestPop = 0, bestYear = 1950;
        for (int i = 0; i <= 100; ++i) {
            cur += diff[i];
            if (cur > bestPop) {
                bestPop = cur;
                bestYear = 1950 + i;
            }
        }
        return bestYear;
    }
};