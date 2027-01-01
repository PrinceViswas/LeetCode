class Solution {
public:
    int countSubarrays(vector<int>& nums, int k) {
        int n = static_cast<int>(nums.size());
        int pos = -1;
        for (int i = 0; i < n; ++i) {
            if (nums[i] == k) {
                pos = i;
                break;
            }
        }

        unordered_map<int, int> leftCnt;
        int bal = 0;
        for (int i = pos; i >= 0; --i) {
            if (nums[i] > k) ++bal;
            else if (nums[i] < k) --bal;
            ++leftCnt[bal];
        }

        bal = 0;
        long long ans = 0;
        for (int i = pos; i < n; ++i) {
            if (nums[i] > k) ++bal;
            else if (nums[i] < k) --bal;
            ans += leftCnt[-bal];
            ans += leftCnt[-bal + 1];
        }
        return static_cast<int>(ans);
    }
};