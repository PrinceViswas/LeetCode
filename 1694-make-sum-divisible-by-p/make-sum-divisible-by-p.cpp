class Solution {
public:
    int minSubarray(vector<int>& nums, int p) {
        long long total = 0;
        for (int x : nums) total += x;
        int need = static_cast<int>(total % p);
        if (need == 0) return 0;

        unordered_map<int, int> lastIdx;
        lastIdx[0] = -1;

        long long prefix = 0;
        int n = static_cast<int>(nums.size());
        int ans = n;

        for (int i = 0; i < n; ++i) {
            prefix = (prefix + nums[i]) % p;
            int target = static_cast<int>((prefix - need + p) % p);
            auto it = lastIdx.find(target);
            if (it != lastIdx.end()) {
                ans = min(ans, i - it->second);
            }
            lastIdx[static_cast<int>(prefix)] = i;
        }
        return ans < n ? ans : -1;
    }
};