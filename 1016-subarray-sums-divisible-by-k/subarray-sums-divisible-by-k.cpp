class Solution {
public:
    int subarraysDivByK(vector<int>& nums, int k) {
        vector<int> freq(k, 0);
        freq[0] = 1;
        long long pref = 0;
        int ans = 0;

        for (int x : nums) {
            pref += x;
            int rem = static_cast<int>((pref % k + k) % k);
            ans += freq[rem];
            ++freq[rem];
        }
        return ans;
    }
};