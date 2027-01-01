class Solution {
public:
    int numOfSubarrays(vector<int>& arr) {
        const int MOD = 1'000'000'007;
        long long oddCnt = 0, evenCnt = 1, pref = 0, ans = 0;
        for (int x : arr) {
            pref += x;
            if (pref & 1) {
                ans = (ans + evenCnt) % MOD;
                ++oddCnt;
            } else {
                ans = (ans + oddCnt) % MOD;
                ++evenCnt;
            }
        }
        return static_cast<int>(ans);
    }
};