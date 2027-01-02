class Solution {
public:
    vector<vector<int>> subsets(vector<int>& nums) {
        vector<vector<int>> res;
        vector<int> path;

        auto dfs = [&](auto& self, int start) -> void {
            res.push_back(path);
            for (int i = start; i < static_cast<int>(nums.size()); ++i) {
                path.push_back(nums[i]);
                self(self, i + 1);
                path.pop_back();
            }
        };

        dfs(dfs, 0);
        return res;
    }
};