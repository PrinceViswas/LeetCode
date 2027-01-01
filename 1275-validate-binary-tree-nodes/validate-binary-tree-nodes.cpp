class Solution {
public:
    bool validateBinaryTreeNodes(int n, vector<int>& leftChild, vector<int>& rightChild) {
        vector<int> inDeg(n, 0);
        for (int i = 0; i < n; ++i) {
            if (leftChild[i] != -1 && ++inDeg[leftChild[i]] > 1) return false;
            if (rightChild[i] != -1 && ++inDeg[rightChild[i]] > 1) return false;
        }

        int root = -1;
        for (int i = 0; i < n; ++i) {
            if (inDeg[i] == 0) {
                if (root != -1) return false;
                root = i;
            }
        }
        if (root == -1) return false;

        vector<bool> vis(n, false);
        queue<int> q;
        q.push(root);
        vis[root] = true;
        int seen = 0;

        while (!q.empty()) {
            int u = q.front();
            q.pop();
            ++seen;
            for (int v : {leftChild[u], rightChild[u]}) {
                if (v != -1) {
                    if (vis[v]) return false;
                    vis[v] = true;
                    q.push(v);
                }
            }
        }
        return seen == n;
    }
};