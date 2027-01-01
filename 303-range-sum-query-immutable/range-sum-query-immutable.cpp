class NumArray {
    vector<long long> pref;
public:
    NumArray(vector<int>& nums) : pref(nums.size() + 1, 0) {
        for (size_t i = 0; i < nums.size(); ++i) {
            pref[i + 1] = pref[i] + nums[i];
        }
    }

    int sumRange(int left, int right) {
        return static_cast<int>(pref[right + 1] - pref[left]);
    }
};