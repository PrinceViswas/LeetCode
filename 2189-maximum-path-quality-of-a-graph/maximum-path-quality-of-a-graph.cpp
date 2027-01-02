class Solution {
public:
    int maximalPathQuality(vector<int>& values, vector<vector<int>>& edges, int maxTime) {
        int n = static_cast<int>(values.size());
        vector<vector<pair<int, int>>> adj(n);
        for (const auto& e : edges) {
            adj[e[0]].push_back({e[1], e[2]});
            adj[e[1]].push_back({e[0], e[2]});
        }

        vector<int> visited(n, 0);
        visited[0] = 1;
        int best = values[0];

        auto dfs = [&](auto& self, int u, int time_left, int cur_quality) -> void {
            if (u == 0) best = max(best, cur_quality);
            for (auto [v, w] : adj[u]) {
                if (w > time_left) continue;
                int add = (visited[v] == 0) ? values[v] : 0;
                ++visited[v];
                self(self, v, time_left - w, cur_quality + add);
                --visited[v];
            }
        };

        dfs(dfs, 0, maxTime, values[0]);
        return best;
    }
};