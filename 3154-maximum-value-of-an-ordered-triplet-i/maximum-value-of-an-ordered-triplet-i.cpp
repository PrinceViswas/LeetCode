class Solution {
public:
    long long maximumTripletValue(vector<int>& nums) {
        long long ans = 0, maxVal = 0, maxDiff = 0;
        for (int x : nums) {
            ans = max(ans, maxDiff * x);
            maxDiff = max(maxDiff, maxVal - x);
            maxVal = max(maxVal, static_cast<long long>(x));
        }
        return ans;
    }
};