class Solution {
    int scoreArray(const vector<int>& arr) {
        int m = static_cast<int>(arr.size());
        if (m <= 1) return 0;

        vector<int> pref(m), suf(m);
        pref[0] = arr[0];
        for (int i = 1; i < m; ++i) {
            pref[i] = std::gcd(pref[i - 1], arr[i]);
        }

        suf[m - 1] = arr[m - 1];
        for (int i = m - 2; i >= 0; --i) {
            suf[i] = std::gcd(suf[i + 1], arr[i]);
        }

        int score = 0;
        for (int i = 0; i < m - 1; ++i) {
            if (pref[i] == suf[i + 1]) ++score;
        }
        return score;
    }

public:
    int maxValidSplits(vector<int>& nums) {
        int n = static_cast<int>(nums.size());
        int best = scoreArray(nums);

        vector<int> arr;
        arr.reserve(n - 1);
        for (int skip = 0; skip < n; ++skip) {
            arr.clear();
            for (int i = 0; i < n; ++i) {
                if (i != skip) arr.push_back(nums[i]);
            }
            best = max(best, scoreArray(arr));
        }
        return best;
    }
};