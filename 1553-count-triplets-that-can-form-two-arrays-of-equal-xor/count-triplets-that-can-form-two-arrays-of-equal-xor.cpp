class Solution {
public:
    int countTriplets(vector<int>& arr) {
        unordered_map<int, int> countMap, sumMap;
        countMap[0] = 1;
        sumMap[0] = -1;

        int pref = 0, ans = 0;
        for (int i = 0; i < static_cast<int>(arr.size()); ++i) {
            pref ^= arr[i];
            if (countMap.count(pref)) {
                ans += countMap[pref] * i - sumMap[pref] - countMap[pref];
            }
            ++countMap[pref];
            sumMap[pref] += i;
        }
        return ans;
    }
};