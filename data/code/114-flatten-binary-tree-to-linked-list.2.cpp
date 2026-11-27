// 解法二：逆前序递归（右 - 左 - 根），用 prev 记住已经排好的链表头
class Solution {
public:
    void flatten(TreeNode* root) {
        TreeNode* prev = nullptr;
        build(root, prev);
    }

private:
    void build(TreeNode* node, TreeNode*& prev) {
        if (node == nullptr) return;
        build(node->right, prev);   // 右子树先排好，prev 指向它的链头
        build(node->left, prev);    // 左子树接在右子树前面
        node->left = nullptr;
        node->right = prev;         // 自己成为整段的头
        prev = node;
    }
};
