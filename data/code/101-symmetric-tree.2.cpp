// 解法二：递归比较两个节点是否互为镜像，时间 O(n)，空间 O(h)
class Solution {
public:
    bool isSymmetric(TreeNode* root) {
        return root == nullptr || mirror(root->left, root->right);
    }

private:
    bool mirror(TreeNode* a, TreeNode* b) {
        if (!a && !b) return true;     // 同时走到空，这一支对称
        if (!a || !b) return false;    // 一空一非空，结构已经不对称
        return a->val == b->val
            && mirror(a->left, b->right)    // 交叉比较才是镜像
            && mirror(a->right, b->left);
    }
};
