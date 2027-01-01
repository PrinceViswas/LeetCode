class Solution {
public:
    vector<int> goodDaysToRobBank(vector<int>& security, int time) {
        int n = static_cast<int>(security.size());
        if (time == 0) {
            vector<int> ans(n);
            iota(ans.begin(), ans.end(), 0);
            return ans;
        }

        vector<int> nonInc(n, 0), nonDec(n, 0);
        for (int i = 1; i < n; ++i) {
            if (security[i] <= security[i - 1]) nonInc[i] = nonInc[i - 1] + 1;
        }
        for (int i = n - 2; i >= 0; --i) {
            if (security[i] <= security[i + 1]) nonDec[i] = nonDec[i + 1] + 1;
        }

        vector<int> ans;
        for (int i = time; i < n - time; ++i) {
            if (nonInc[i] >= time && nonDec[i] >= time) {
                ans.push_back(i);
            }
        }
        return ans;
    }
};