class Solution {
public:
    bool carPooling(vector<vector<int>>& trips, int capacity) {
        vector<int> diff(1002, 0);
        for (const auto& t : trips) {
            diff[t[1]] += t[0];
            diff[t[2]] -= t[0];
        }
        long long cur = 0;
        for (int loc = 0; loc <= 1000; ++loc) {
            cur += diff[loc];
            if (cur > capacity) return false;
        }
        return true;
    }
};