class Solution {
public:
    int minOperations(vector<int>& nums) {
        int n = nums.size();
        int mx = *max_element(nums.begin(), nums.end());
        vector<int> spf(mx + 1, 0);
        for (int i = 2; i <= mx; ++i) {
            if (spf[i] == 0) {
                for (int j = i; j <= mx; j += i) {
                    if (spf[j] == 0) spf[j] = i;
                }
            }
        }

        int ops = 0;
        for (int i = n - 2; i >= 0; --i) {
            if (nums[i] > nums[i + 1]) {
                if (spf[nums[i]] == 0) return -1;
                nums[i] = spf[nums[i]];
                if (nums[i] > nums[i + 1]) return -1;
                ++ops;
            }
        }
        return ops;
    }
};