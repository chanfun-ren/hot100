// 解法一：对每个节点都去查左右子树的极值，时间 O(n·h)（最坏 O(n²)），空间 O(h)
class Solution {
public:
    bool isValidBST(TreeNode* root) {
        if (!root) return true;
        // 只跟左右孩子比是错的，必须跟整棵左子树的最大值、整棵右子树的最小值比
        if (root->left && maxOf(root->left) >= root->val) return false;
        if (root->right && minOf(root->right) <= root->val) return false;
        return isValidBST(root->left) && isValidBST(root->right);
    }

private:
    int maxOf(TreeNode* node) {
        while (node->right) node = node->right;   // BST 局部有序，最右就是最大
        return node->val;
    }

    int minOf(TreeNode* node) {
        while (node->left) node = node->left;
        return node->val;
    }
};
