class Solution {
public:
    long long countInterestingSubarrays(vector<int>& nums, int modulo, int k) {
        unordered_map<int, long long> freq;
        freq[0] = 1;
        long long pref = 0, ans = 0;

        for (int x : nums) {
            if (x % modulo == k) ++pref;
            int rem = static_cast<int>(pref % modulo);
            int target = (rem - k + modulo) % modulo;
            ans += freq[target];
            ++freq[rem];
        }
        return ans;
    }
};