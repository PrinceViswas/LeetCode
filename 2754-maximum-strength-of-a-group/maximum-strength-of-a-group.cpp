class Solution {
public:
    long long maxStrength(vector<int>& nums) {
        int n = static_cast<int>(nums.size());
        long long best = LLONG_MIN;

        auto dfs = [&](auto& self, int idx, long long prod, bool picked) -> void {
            if (idx == n) {
                if (picked) best = max(best, prod);
                return;
            }
            // Include nums[idx]
            self(self, idx + 1, picked ? prod * nums[idx] : nums[idx], true);
            // Exclude nums[idx]
            self(self, idx + 1, prod, picked);
        };

        dfs(dfs, 0, 1, false);
        return best;
    }
};