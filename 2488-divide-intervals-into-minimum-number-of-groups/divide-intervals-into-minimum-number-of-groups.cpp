class Solution {
public:
    int minGroups(vector<vector<int>>& intervals) {
        vector<pair<int, int>> events;
        events.reserve(intervals.size() * 2);
        for (const auto& iv : intervals) {
            events.push_back({iv[0], 1});
            events.push_back({iv[1] + 1, -1});
        }
        sort(events.begin(), events.end());

        int cur = 0, ans = 0;
        for (const auto& [pos, delta] : events) {
            cur += delta;
            ans = max(ans, cur);
        }
        return ans;
    }
};