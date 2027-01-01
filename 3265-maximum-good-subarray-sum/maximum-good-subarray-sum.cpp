class Solution {
public:
    long long maximumSubarraySum(vector<int>& nums, int k) {
        unordered_map<long long, long long> minPref;
        long long pref = 0;
        long long ans = LLONG_MIN;

        for (int x : nums) {
            long long val = x;
            long long t1 = val - k;
            long long t2 = val + k;
            long long nextPref = pref + val;

            if (minPref.count(t1)) ans = max(ans, nextPref - minPref[t1]);
            if (minPref.count(t2)) ans = max(ans, nextPref - minPref[t2]);

            auto it = minPref.find(val);
            if (it == minPref.end() || pref < it->second) {
                minPref[val] = pref;
            }
            pref = nextPref;
        }
        return ans == LLONG_MIN ? 0 : ans;
    }
};