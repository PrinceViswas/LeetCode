class Solution {
public:
    vector<int> distanceK(TreeNode* root, TreeNode* target, int k) {
        unordered_map<TreeNode*, TreeNode*> parent;
        function<void(TreeNode*, TreeNode*)> markParents = [&](TreeNode* node, TreeNode* par) {
            if (!node) return;
            parent[node] = par;
            markParents(node->left, node);
            markParents(node->right, node);
        };
        markParents(root, nullptr);

        queue<TreeNode*> q;
        unordered_set<TreeNode*> visited;
        q.push(target);
        visited.insert(target);

        int dist = 0;
        while (!q.empty()) {
            if (dist == k) break;
            int sz = q.size();
            for (int i = 0; i < sz; ++i) {
                TreeNode* node = q.front();
                q.pop();
                for (TreeNode* nxt : {node->left, node->right, parent[node]}) {
                    if (nxt && !visited.count(nxt)) {
                        visited.insert(nxt);
                        q.push(nxt);
                    }
                }
            }
            ++dist;
        }

        vector<int> ans;
        while (!q.empty()) {
            ans.push_back(q.front()->val);
            q.pop();
        }
        return ans;
    }
};