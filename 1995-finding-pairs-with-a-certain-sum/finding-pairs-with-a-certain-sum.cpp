class FindSumPairs {
private:
    vector<int> nums1;
    vector<int> nums2;
    unordered_map<int, int> freq2;

public:
    FindSumPairs(vector<int>& nums1, vector<int>& nums2)
        : nums1(nums1), nums2(nums2) {
        for (int x : nums2) {
            ++freq2[x];
        }
    }

    void add(int index, int val) {
        int oldVal = nums2[index];
        --freq2[oldVal];
        nums2[index] = oldVal + val;
        ++freq2[nums2[index]];
    }

    int count(int tot) {
        int total = 0;
        for (int x : nums1) {
            auto it = freq2.find(tot - x);
            if (it != freq2.end()) {
                total += it->second;
            }
        }
        return total;
    }
};