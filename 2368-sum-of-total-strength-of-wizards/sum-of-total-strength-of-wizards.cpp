class Solution {
public:
    int totalStrength(vector<int>& strength) {
        const long long MOD = 1'000'000'007;
        int n = static_cast<int>(strength.size());

        vector<long long> pref(n + 1, 0);
        for (int i = 0; i < n; ++i) {
            pref[i + 1] = (pref[i] + strength[i]) % MOD;
        }

        vector<long long> prefPref(n + 2, 0);
        for (int i = 0; i <= n; ++i) {
            prefPref[i + 1] = (prefPref[i] + pref[i]) % MOD;
        }

        vector<int> left(n, -1), right(n, n);
        vector<int> st;
        for (int i = 0; i < n; ++i) {
            while (!st.empty() && strength[st.back()] >= strength[i]) {
                right[st.back()] = i;
                st.pop_back();
            }
            if (!st.empty()) left[i] = st.back();
            st.push_back(i);
        }

        long long ans = 0;
        for (int i = 0; i < n; ++i) {
            int l = left[i] + 1;
            int r = right[i] - 1;
            long long leftCnt = i - l + 1;
            long long rightCnt = r - i + 1;

            long long rightSum = (prefPref[r + 2] - prefPref[i + 1] + MOD) % MOD;
            long long leftSum = (prefPref[i + 1] - prefPref[l] + MOD) % MOD;

            long long contrib = (rightSum * leftCnt % MOD - leftSum * rightCnt % MOD + MOD) % MOD;
            ans = (ans + contrib * strength[i]) % MOD;
        }
        return static_cast<int>(ans);
    }
};