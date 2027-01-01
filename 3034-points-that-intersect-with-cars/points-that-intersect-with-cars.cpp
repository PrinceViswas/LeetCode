class Solution {
public:
    int numberOfPoints(vector<vector<int>>& nums) {
        array<int, 103> diff{};
        for (const auto& iv : nums) {
            ++diff[iv[0]];
            --diff[iv[1] + 1];
        }

        int cur = 0, ans = 0;
        for (int x = 1; x <= 100; ++x) {
            cur += diff[x];
            if (cur > 0) ++ans;
        }
        return ans;
    }
};