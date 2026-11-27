// 解法一：递归中序把整棵树的值收进数组，再取第 k-1 个，时间 O(n)，空间 O(n)
class Solution {
public:
    int kthSmallest(TreeNode* root, int k) {
        vector<int> inorder;
        collect(root, inorder);
        return inorder[k - 1];   // 题目保证 1 ≤ k ≤ 节点数，下标一定合法
    }

private:
    void collect(TreeNode* node, vector<int>& out) {
        if (!node) return;
        collect(node->left, out);
        out.push_back(node->val);
        collect(node->right, out);
    }
};
