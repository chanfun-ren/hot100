// 解法二：递归，先交换当前节点的两个孩子，再分别翻转两棵子树，时间 O(n)，空间 O(h)
class Solution {
public:
    TreeNode* invertTree(TreeNode* root) {
        if (!root) return nullptr;
        swap(root->left, root->right);   // 前序：自己这一层先换好，剩下的交给递归
        invertTree(root->left);
        invertTree(root->right);
        return root;
    }
};
