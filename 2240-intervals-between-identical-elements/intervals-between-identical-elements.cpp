class Solution {
public:
    vector<long long> getDistances(vector<int>& arr) {
        unordered_map<int, vector<int>> groups;
        for (int i = 0; i < static_cast<int>(arr.size()); ++i) {
            groups[arr[i]].push_back(i);
        }

        vector<long long> ans(arr.size(), 0);
        for (const auto& [val, idx] : groups) {
            int m = static_cast<int>(idx.size());
            vector<long long> pref(m + 1, 0);
            for (int i = 0; i < m; ++i) pref[i + 1] = pref[i] + idx[i];

            for (int j = 0; j < m; ++j) {
                long long left = static_cast<long long>(idx[j]) * j - pref[j];
                long long right = (pref[m] - pref[j + 1]) - static_cast<long long>(idx[j]) * (m - 1 - j);
                ans[idx[j]] = left + right;
            }
        }
        return ans;
    }
};