class Solution {
public:
    vector<bool> canEat(vector<int>& candiesCount, vector<vector<int>>& queries) {
        int n = static_cast<int>(candiesCount.size());
        vector<long long> pref(n + 1, 0);
        for (int i = 0; i < n; ++i) {
            pref[i + 1] = pref[i] + candiesCount[i];
        }

        vector<bool> ans;
        ans.reserve(queries.size());
        for (const auto& q : queries) {
            int type = q[0];
            long long day = q[1];
            long long cap = q[2];

            long long earliest = day + 1;
            long long latest = (day + 1) * cap;
            bool ok = (earliest <= pref[type + 1]) && (latest > pref[type]);
            ans.push_back(ok);
        }
        return ans;
    }
};