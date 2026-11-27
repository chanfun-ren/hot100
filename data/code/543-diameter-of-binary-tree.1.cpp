// 解法一：对每个节点求左右子树高度再相加，时间 O(n²)，空间 O(h)
class Solution {
public:
    int diameterOfBinaryTree(TreeNode* root) {
        if (!root) return 0;
        int throughRoot = depth(root->left) + depth(root->right);   // 当前节点当拐点
        int inLeft = diameterOfBinaryTree(root->left);              // 最长路径全在左边
        int inRight = diameterOfBinaryTree(root->right);            // 最长路径全在右边
        return max(throughRoot, max(inLeft, inRight));
    }

private:
    int depth(TreeNode* node) {   // 节点个数高度，空树为 0
        if (!node) return 0;
        return 1 + max(depth(node->left), depth(node->right));
    }
};
