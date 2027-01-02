class Solution {
public:
    vector<long long> maximumEvenSplit(long long finalSum) {
        if (finalSum % 2 != 0) return {};
        vector<long long> res;
        long long cur = 2;
        while (finalSum >= cur) {
            res.push_back(cur);
            finalSum -= cur;
            cur += 2;
        }
        if (!res.empty()) res.back() += finalSum;
        return res;
    }
};