class Solution {
    vector<vector<int>> adj, coprime;
    vector<int> nums, ans;
    array<int, 51> lastNode, lastDepth;

    void dfs(int u, int p, int depth) {
        int bestNode = -1, bestDepth = -1;
        for (int v : coprime[nums[u]]) {
            if (lastNode[v] != -1 && lastDepth[v] > bestDepth) {
                bestDepth = lastDepth[v];
                bestNode = lastNode[v];
            }
        }
        ans[u] = bestNode;

        int prevNode = lastNode[nums[u]];
        int prevDepth = lastDepth[nums[u]];
        lastNode[nums[u]] = u;
        lastDepth[nums[u]] = depth;

        for (int nxt : adj[u]) {
            if (nxt != p) dfs(nxt, u, depth + 1);
        }

        lastNode[nums[u]] = prevNode;
        lastDepth[nums[u]] = prevDepth;
    }

public:
    vector<int> getCoprimes(vector<int>& nums, vector<vector<int>>& edges) {
        int n = nums.size();
        this->nums = nums;
        adj.assign(n, {});
        ans.assign(n, -1);
        coprime.assign(51, {});
        lastNode.fill(-1);
        lastDepth.fill(-1);

        for (int i = 1; i <= 50; ++i) {
            for (int j = 1; j <= 50; ++j) {
                if (std::gcd(i, j) == 1) coprime[i].push_back(j);
            }
        }
        for (auto& e : edges) {
            adj[e[0]].push_back(e[1]);
            adj[e[1]].push_back(e[0]);
        }
        dfs(0, -1, 0);
        return ans;
    }
};