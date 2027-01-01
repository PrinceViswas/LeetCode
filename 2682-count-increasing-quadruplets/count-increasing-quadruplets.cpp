class Solution {
public:
    long long countQuadruplets(vector<int>& nums) {
        int n = static_cast<int>(nums.size());

        // greaterRight[k][v]: count of l > k with nums[l] > v
        vector<vector<int>> greaterRight(n, vector<int>(n + 1, 0));
        for (int k = n - 2; k >= 0; --k) {
            greaterRight[k] = greaterRight[k + 1];
            for (int v = 1; v < nums[k + 1]; ++v) {
                ++greaterRight[k][v];
            }
        }

        // lessLeft[j][v]: count of i < j with nums[i] < v
        vector<int> lessLeft(n + 1, 0);
        long long ans = 0;

        for (int j = 0; j < n; ++j) {
            if (j > 0) {
                // Increment lessLeft[v] for all v > nums[j - 1]
                vector<int> diff(n + 2, 0);
                diff[nums[j - 1] + 1] += 1;
                int add = 0;
                for (int v = 1; v <= n; ++v) {
                    add += diff[v];
                    lessLeft[v] += add;
                }
            }

            for (int k = j + 1; k < n - 1; ++k) {
                if (nums[j] > nums[k]) {
                    ans += static_cast<long long>(lessLeft[nums[k]]) * greaterRight[k][nums[j]];
                }
            }
        }

        return ans;
    }
};