class Solution {
public:
    TreeNode* getTargetCopy(TreeNode* original, TreeNode* cloned, TreeNode* target) {
        if (!original) return nullptr;
        if (original == target) return cloned;
        TreeNode* leftRes = getTargetCopy(original->left, cloned->left, target);
        if (leftRes) return leftRes;
        return getTargetCopy(original->right, cloned->right, target);
    }
};