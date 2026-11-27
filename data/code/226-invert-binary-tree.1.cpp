// 解法一：队列 BFS，逐节点交换左右孩子，时间 O(n)，空间 O(w)
class Solution {
public:
    TreeNode* invertTree(TreeNode* root) {
        if (!root) return nullptr;
        queue<TreeNode*> pending;
        pending.push(root);
        while (!pending.empty()) {
            TreeNode* node = pending.front();
            pending.pop();
            swap(node->left, node->right);   // 交换与访问顺序无关，每个节点做一次即可
            if (node->left) pending.push(node->left);
            if (node->right) pending.push(node->right);
        }
        return root;
    }
};
