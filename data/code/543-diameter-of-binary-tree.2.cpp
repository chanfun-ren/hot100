// 解法二：后序 DFS，一趟同时得到高度与直径，时间 O(n)，空间 O(h)
class Solution {
public:
    int diameterOfBinaryTree(TreeNode* root) {
        int best = 0;
        height(root, best);
        return best;
    }

private:
    // 返回以 node 为根的子树高度（节点个数，空树为 0），顺路把直径收口到 best
    int height(TreeNode* node, int& best) {
        if (!node) return 0;
        int leftH = height(node->left, best);
        int rightH = height(node->right, best);
        best = max(best, leftH + rightH);   // 以当前节点为拐点的路径，边数正好是左右高之和
        return 1 + max(leftH, rightH);      // 父亲只关心高度，不关心直径
    }
};
