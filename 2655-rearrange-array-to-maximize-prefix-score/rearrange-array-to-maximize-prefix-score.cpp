class Solution {
public:
    int maxScore(vector<int>& nums) {
        sort(nums.begin(), nums.end(), greater<int>());
        long long prefix = 0;
        int score = 0;
        for (int x : nums) {
            prefix += x;
            if (prefix > 0) ++score;
        }
        return score;
    }
};