class Solution {
public:
    vector<vector<long long>> splitPainting(vector<vector<int>>& segments) {
        map<long long, long long> diff;
        for (const auto& seg : segments) {
            diff[seg[0]] += seg[2];
            diff[seg[1]] -= seg[2];
        }

        vector<vector<long long>> ans;
        long long cur = 0;
        long long prev = -1;
        for (const auto& [pos, delta] : diff) {
            if (prev != -1 && cur > 0) {
                ans.push_back({prev, pos, cur});
            }
            cur += delta;
            prev = pos;
        }
        return ans;
    }
};