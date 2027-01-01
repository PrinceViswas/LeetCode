class Solution {
public:
    int longestWPI(vector<int>& hours) {
        int n = static_cast<int>(hours.size());
        vector<int> pref(n + 1, 0);
        for (int i = 0; i < n; ++i) {
            pref[i + 1] = pref[i] + (hours[i] > 8 ? 1 : -1);
        }

        vector<int> st;
        for (int i = 0; i <= n; ++i) {
            if (st.empty() || pref[i] < pref[st.back()]) {
                st.push_back(i);
            }
        }

        int ans = 0;
        for (int j = n; j >= 0; --j) {
            while (!st.empty() && pref[st.back()] < pref[j]) {
                ans = max(ans, j - st.back());
                st.pop_back();
            }
        }
        return ans;
    }
};