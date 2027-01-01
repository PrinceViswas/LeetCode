class Solution {
public:
    vector<int> answerQueries(vector<int>& nums, vector<int>& queries) {
        sort(nums.begin(), nums.end());
        int n = static_cast<int>(nums.size());
        vector<long long> pref(n + 1, 0);
        for (int i = 0; i < n; ++i) pref[i + 1] = pref[i] + nums[i];

        vector<int> ans;
        ans.reserve(queries.size());
        for (int q : queries) {
            int cnt = static_cast<int>(upper_bound(pref.begin(), pref.end(), q) - pref.begin()) - 1;
            ans.push_back(cnt);
        }
        return ans;
    }
};