class Solution {
public:
    bool checkArray(vector<int>& nums, int k) {
        int n = static_cast<int>(nums.size());
        vector<long long> diff(n + 1, 0);
        long long cur = 0;

        for (int i = 0; i < n; ++i) {
            cur -= diff[i];
            long long rem = nums[i] - cur;
            if (rem < 0) return false;
            if (rem > 0) {
                if (i + k > n) return false;
                cur += rem;
                diff[i + k] += rem;
            }
        }
        return true;
    }
};