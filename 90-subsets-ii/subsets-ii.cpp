class Solution {
public:
    vector<vector<int>> subsetsWithDup(vector<int>& nums) {
        sort(nums.begin(), nums.end());
        vector<vector<int>> res;
        vector<int> path;

        auto dfs = [&](auto& self, int start) -> void {
            res.push_back(path);
            for (int i = start; i < static_cast<int>(nums.size()); ++i) {
                if (i > start && nums[i] == nums[i - 1]) continue;
                path.push_back(nums[i]);
                self(self, i + 1);
                path.pop_back();
            }
        };

        dfs(dfs, 0);
        return res;
    }
};