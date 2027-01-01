class Solution {
public:
    int bestRotation(vector<int>& nums) {
        int n = static_cast<int>(nums.size());
        vector<int> diff(n + 1, 0);

        for (int i = 0; i < n; ++i) {
            int low = (i + 1) % n;
            int high = (i - nums[i] + 1 + n) % n;
            ++diff[low];
            --diff[high];
            if (low > high) {
                ++diff[0];
            }
        }

        int bestK = 0, bestScore = -1, cur = 0;
        for (int k = 0; k < n; ++k) {
            cur += diff[k];
            if (cur > bestScore) {
                bestScore = cur;
                bestK = k;
            }
        }
        return bestK;
    }
};