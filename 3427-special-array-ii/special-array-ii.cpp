class Solution {
public:
    vector<bool> isArraySpecial(vector<int>& nums, vector<vector<int>>& queries) {
        int n = static_cast<int>(nums.size());
        vector<int> badPref(n, 0);
        for (int i = 0; i + 1 < n; ++i) {
            int sameParity = ((nums[i] & 1) == (nums[i + 1] & 1)) ? 1 : 0;
            badPref[i + 1] = badPref[i] + sameParity;
        }

        vector<bool> ans;
        ans.reserve(queries.size());
        for (const auto& q : queries) {
            ans.push_back(badPref[q[1]] - badPref[q[0]] == 0);
        }
        return ans;
    }
};