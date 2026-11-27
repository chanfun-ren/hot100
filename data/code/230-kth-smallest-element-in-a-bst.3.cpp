// 解法三：Morris 中序，借用空闲的右指针当线索，时间 O(n)，额外空间 O(1)
class Solution {
public:
    int kthSmallest(TreeNode* root, int k) {
        TreeNode* cur = root;
        while (cur) {
            if (!cur->left) {
                // 没有左子树：当前节点就是本步的中序位置
                if (--k == 0) return cur->val;
                cur = cur->right;
                continue;
            }
            // 找左子树的最右节点，它是 cur 在中序下的直接前驱
            TreeNode* predecessor = cur->left;
            while (predecessor->right && predecessor->right != cur) {
                predecessor = predecessor->right;
            }
            if (!predecessor->right) {
                predecessor->right = cur;   // 第一次到：搭线索，然后钻进左子树
                cur = cur->left;
            } else {
                predecessor->right = nullptr;   // 第二次到：线索用过，拆掉还原
                if (--k == 0) return cur->val;
                cur = cur->right;
            }
        }
        return -1;   // 题目保证 k 合法，不会走到这里
    }
};
