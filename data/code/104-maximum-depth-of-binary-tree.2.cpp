// 解法二：DFS 递归，子树高度 = 1 + max(左高, 右高)，时间 O(n)，空间 O(h)
class Solution {
public:
    int maxDepth(TreeNode* root) {
        if (!root) return 0;   // 空树高度为 0，同时兜住了后面的解引用
        return 1 + max(maxDepth(root->left), maxDepth(root->right));
    }
};
