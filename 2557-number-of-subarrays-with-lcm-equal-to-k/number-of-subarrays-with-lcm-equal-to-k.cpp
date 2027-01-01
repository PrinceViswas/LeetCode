class Solution {
public:
    int subarrayLCM(vector<int>& nums, int k) {
        int n = nums.size(), ans = 0;
        for (int i = 0; i < n; ++i) {
            long long cur = 1;
            for (int j = i; j < n; ++j) {
                if (k % nums[j] != 0) break;
                cur = std::lcm(cur, (long long)nums[j]);
                if (cur > k) break;
                if (cur == k) ++ans;
            }
        }
        return ans;
    }
};