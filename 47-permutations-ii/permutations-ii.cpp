class Solution {
public:
    vector<vector<int>> permuteUnique(vector<int>& nums) {
        sort(nums.begin(), nums.end());
        vector<vector<int>> res;
        vector<int> current;
        vector<bool> used(nums.size(), false);

        auto backtrack = [&](auto& self) -> void {
            if (current.size() == nums.size()) {
                res.push_back(current);
                return;
            }

            for (int i = 0; i < static_cast<int>(nums.size()); ++i) {
                if (used[i]) continue;
                if (i > 0 && nums[i] == nums[i - 1] && !used[i - 1]) continue;

                used[i] = true;
                current.push_back(nums[i]);
                self(self);
                current.pop_back();
                used[i] = false;
            }
        };

        backtrack(backtrack);
        return res;
    }
};