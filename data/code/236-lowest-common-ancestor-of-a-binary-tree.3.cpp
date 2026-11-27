// 解法三：后序递归，返回值携带「子树里找到了谁」，时间 O(n)，空间 O(h)
class Solution {
public:
    TreeNode* lowestCommonAncestor(TreeNode* root, TreeNode* p, TreeNode* q) {
        if (!root || root == p || root == q) return root;    // 空或命中目标，把信号往上抛
        TreeNode* left = lowestCommonAncestor(root->left, p, q);
        TreeNode* right = lowestCommonAncestor(root->right, p, q);
        if (left && right) return root;                      // 左右各命中一个，当前节点就是分叉点
        return left ? left : right;                          // 只有一侧有结果，继续往上抛
    }
};
