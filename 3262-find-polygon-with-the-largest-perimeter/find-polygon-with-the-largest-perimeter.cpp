class Solution {
public:
    long long largestPerimeter(vector<int>& nums) {
        sort(nums.begin(), nums.end());
        long long total = 0;
        for (int x : nums) total += x;

        for (int i = static_cast<int>(nums.size()) - 1; i >= 2; --i) {
            total -= nums[i];
            if (total > nums[i]) {
                return total + nums[i];
            }
        }
        return -1;
    }
};