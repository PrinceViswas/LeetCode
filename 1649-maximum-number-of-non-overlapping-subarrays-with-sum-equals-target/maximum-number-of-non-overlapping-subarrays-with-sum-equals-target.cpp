class Solution {
public:
    int maxNonOverlapping(vector<int>& nums, int target) {
        unordered_set<long long> seen;
        seen.insert(0);
        long long prefix = 0;
        int ans = 0;

        for (int x : nums) {
            prefix += x;
            if (seen.count(prefix - target)) {
                ++ans;
                seen.clear();
            }
            seen.insert(prefix);
        }
        return ans;
    }
};