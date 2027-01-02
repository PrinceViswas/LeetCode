class Solution {
public:
    int countMaxOrSubsets(vector<int>& nums) {
        int max_or = 0;
        for (int x : nums) max_or |= x;

        int count = 0;
        auto dfs = [&](auto& self, int idx, int cur_or) -> void {
            if (idx == static_cast<int>(nums.size())) {
                if (cur_or == max_or) ++count;
                return;
            }
            self(self, idx + 1, cur_or | nums[idx]);
            self(self, idx + 1, cur_or);
        };

        dfs(dfs, 0, 0);
        return count;
    }
};