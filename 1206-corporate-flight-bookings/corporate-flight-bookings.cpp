class Solution {
public:
    vector<int> corpFlightBookings(vector<vector<int>>& bookings, int n) {
        vector<long long> diff(n + 2, 0);
        for (const auto& b : bookings) {
            diff[b[0]] += b[2];
            diff[b[1] + 1] -= b[2];
        }
        vector<int> ans(n, 0);
        long long cur = 0;
        for (int i = 1; i <= n; ++i) {
            cur += diff[i];
            ans[i - 1] = static_cast<int>(cur);
        }
        return ans;
    }
};