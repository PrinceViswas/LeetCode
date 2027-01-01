class Solution {
public:
    int findMaxLength(vector<int>& nums) {
        unordered_map<int, int> firstIdx;
        firstIdx[0] = -1;

        int balance = 0;
        int maxLen = 0;

        for (int i = 0; i < static_cast<int>(nums.size()); ++i) {
            balance += (nums[i] == 1) ? 1 : -1;
            auto it = firstIdx.find(balance);
            if (it != firstIdx.end()) {
                maxLen = max(maxLen, i - it->second);
            } else {
                firstIdx[balance] = i;
            }
        }

        return maxLen;
    }
};