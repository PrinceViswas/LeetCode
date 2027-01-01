class Solution {
public:
    long long beautifulSubarrays(vector<int>& nums) {
        unordered_map<int, long long> freq;
        freq[0] = 1;
        int pref = 0;
        long long ans = 0;
        for (int x : nums) {
            pref ^= x;
            ans += freq[pref];
            ++freq[pref];
        }
        return ans;
    }
};