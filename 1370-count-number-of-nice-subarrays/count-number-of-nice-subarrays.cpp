class Solution {
public:
    int numberOfSubarrays(vector<int>& nums, int k) {
        unordered_map<int, int> freq;
        freq[0] = 1;
        int pref = 0, ans = 0;
        for (int x : nums) {
            pref += (x & 1);
            auto it = freq.find(pref - k);
            if (it != freq.end()) ans += it->second;
            ++freq[pref];
        }
        return ans;
    }
};