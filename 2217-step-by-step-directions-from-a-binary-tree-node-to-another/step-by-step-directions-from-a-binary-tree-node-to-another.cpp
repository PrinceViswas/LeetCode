class Solution {
    bool findPath(TreeNode* node, int target, string& path) {
        if (!node) return false;
        if (node->val == target) return true;

        path.push_back('L');
        if (findPath(node->left, target, path)) return true;
        path.pop_back();

        path.push_back('R');
        if (findPath(node->right, target, path)) return true;
        path.pop_back();

        return false;
    }
public:
    string getDirections(TreeNode* root, int startValue, int destValue) {
        string startPath, destPath;
        findPath(root, startValue, startPath);
        findPath(root, destValue, destPath);

        size_t i = 0;
        while (i < startPath.size() && i < destPath.size() && startPath[i] == destPath[i]) {
            ++i;
        }
        return string(startPath.size() - i, 'U') + destPath.substr(i);
    }
};