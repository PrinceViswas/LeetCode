class Solution {
public:
    int maxLength(vector<int>& nums) {
        int n = nums.size(), best = 0;
        for (int i = 0; i < n; ++i) {
            long long prod = 1, g = 0, l = 1;
            for (int j = i; j < n; ++j) {
                int x = nums[j];
                g = (j == i) ? x : std::gcd(g, (long long)x);
                l = std::lcm(l, (long long)x);
                if (prod > LLONG_MAX / x) break;
                prod *= x;
                if (prod == g * l) {
                    best = max(best, j - i + 1);
                }
            }
        }
        return best;
    }
};