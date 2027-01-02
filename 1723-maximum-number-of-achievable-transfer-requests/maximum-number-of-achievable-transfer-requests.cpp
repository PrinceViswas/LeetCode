class Solution {
public:
    int maximumRequests(int n, vector<vector<int>>& requests) {
        vector<int> delta(n, 0);
        int best = 0;

        auto dfs = [&](auto& self, int idx, int accepted) -> void {
            if (idx == static_cast<int>(requests.size())) {
                for (int d : delta) if (d != 0) return;
                best = max(best, accepted);
                return;
            }
            // Skip
            self(self, idx + 1, accepted);
            // Accept
            int u = requests[idx][0], v = requests[idx][1];
            --delta[u];
            ++delta[v];
            self(self, idx + 1, accepted + 1);
            ++delta[u];
            --delta[v];
        };

        dfs(dfs, 0, 0);
        return best;
    }
};