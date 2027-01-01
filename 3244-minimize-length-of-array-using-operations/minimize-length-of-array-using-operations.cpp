class Solution {
public:
    int minimumArrayLength(vector<int>& nums) {
        int mn = *min_element(nums.begin(), nums.end());
        for (int x : nums) {
            if (x % mn != 0) return 1;
        }
        int cnt = count(nums.begin(), nums.end(), mn);
        return (cnt + 1) / 2;
    }
};