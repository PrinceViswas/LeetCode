class Solution {
public:
    int amountOfTime(TreeNode* root, int start) {
        unordered_map<int, vector<int>> adj;
        auto buildGraph = [&](auto& self, TreeNode* node, int parent) -> void {
            if (!node) return;
            if (parent != -1) {
                adj[node->val].push_back(parent);
                adj[parent].push_back(node->val);
            }
            self(self, node->left, node->val);
            self(self, node->right, node->val);
        };
        buildGraph(buildGraph, root, -1);

        queue<pair<int, int>> q;
        unordered_set<int> visited;
        q.push({start, 0});
        visited.insert(start);

        int minutes = 0;
        while (!q.empty()) {
            auto [u, d] = q.front();
            q.pop();
            minutes = max(minutes, d);
            for (int v : adj[u]) {
                if (!visited.count(v)) {
                    visited.insert(v);
                    q.push({v, d + 1});
                }
            }
        }
        return minutes;
    }
};