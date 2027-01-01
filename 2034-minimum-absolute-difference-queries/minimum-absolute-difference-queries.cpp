class Solution {
public:
    vector<int> minDifference(vector<int>& nums, vector<vector<int>>& queries) {
        int n = static_cast<int>(nums.size());
        vector<array<int, 101>> pref(n + 1);
        pref[0].fill(0);
        for (int i = 0; i < n; ++i) {
            pref[i + 1] = pref[i];
            ++pref[i + 1][nums[i]];
        }

        vector<int> ans;
        ans.reserve(queries.size());
        for (const auto& q : queries) {
            int l = q[0], r = q[1];
            int prev = -1, best = INT_MAX;
            for (int v = 1; v <= 100; ++v) {
                if (pref[r + 1][v] - pref[l][v] > 0) {
                    if (prev != -1) best = min(best, v - prev);
                    prev = v;
                }
            }
            ans.push_back(best == INT_MAX ? -1 : best);
        }
        return ans;
    }
};