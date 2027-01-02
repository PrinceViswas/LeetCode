class Solution {
public:
    vector<vector<int>> criticalConnections(int n, vector<vector<int>>& connections) {
        vector<vector<int>> adj(n);
        for (const auto& edge : connections) {
            adj[edge[0]].push_back(edge[1]);
            adj[edge[1]].push_back(edge[0]);
        }

        vector<int> disc(n, -1), low(n, -1);
        vector<vector<int>> bridges;
        int timer = 0;

        auto dfs = [&](auto& self, int u, int parent) -> void {
            disc[u] = low[u] = timer++;

            for (int v : adj[u]) {
                if (v == parent) continue;

                if (disc[v] == -1) {
                    self(self, v, u);
                    low[u] = min(low[u], low[v]);
                    if (low[v] > disc[u]) {
                        bridges.push_back({u, v});
                    }
                } else {
                    low[u] = min(low[u], disc[v]);
                }
            }
        };

        for (int i = 0; i < n; ++i) {
            if (disc[i] == -1) {
                dfs(dfs, i, -1);
            }
        }

        return bridges;
    }
};