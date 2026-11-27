// 解法一：枚举每个节点作为起点，向下累加路径和
class Solution {
public:
    int pathSum(TreeNode* root, int targetSum) {
        if (root == nullptr) return 0;
        return countFrom(root, targetSum)      // 起点是 root
             + pathSum(root->left, targetSum)  // 起点在左子树
             + pathSum(root->right, targetSum);// 起点在右子树
    }

private:
    // 只许往下走：从 node 出发、和为 remain 的路径条数
    int countFrom(TreeNode* node, long long remain) {
        if (node == nullptr) return 0;
        remain -= node->val;
        int hit = (remain == 0) ? 1 : 0;   // 停在当前节点正好凑满
        return hit + countFrom(node->left, remain) + countFrom(node->right, remain);
    }
};
