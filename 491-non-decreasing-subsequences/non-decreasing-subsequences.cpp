class Solution {
public:
    vector<vector<int>> findSubsequences(vector<int>& nums) {
        vector<vector<int>> res;
        vector<int> path;

        auto dfs = [&](auto& self, int start) -> void {
            if (static_cast<int>(path.size()) >= 2) {
                res.push_back(path);
            }

            unordered_set<int> used_at_depth;
            for (int i = start; i < static_cast<int>(nums.size()); ++i) {
                if (used_at_depth.count(nums[i])) continue;
                if (!path.empty() && nums[i] < path.back()) continue;

                used_at_depth.insert(nums[i]);
                path.push_back(nums[i]);
                self(self, i + 1);
                path.pop_back();
            }
        };

        dfs(dfs, 0);
        return res;
    }
};