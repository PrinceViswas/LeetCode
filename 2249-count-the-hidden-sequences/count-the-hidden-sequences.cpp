class Solution {
public:
    int numberOfArrays(vector<int>& differences, int lower, int upper) {
        long long cur = 0, minPref = 0, maxPref = 0;
        for (int d : differences) {
            cur += d;
            minPref = min(minPref, cur);
            maxPref = max(maxPref, cur);
        }
        long long span = (static_cast<long long>(upper) - lower) - (maxPref - minPref) + 1;
        return span > 0 ? static_cast<int>(span) : 0;
    }
};