// 解法一：BFS 层序遍历，按层计数，时间 O(n)，空间 O(w)
class Solution {
public:
    int maxDepth(TreeNode* root) {
        if (!root) return 0;
        queue<TreeNode*> level;
        level.push(root);
        int depth = 0;
        while (!level.empty()) {
            int levelSize = (int)level.size();   // 先锁定本层节点数，新入队的孩子不参与本轮
            while (levelSize-- > 0) {
                TreeNode* node = level.front();
                level.pop();
                if (node->left) level.push(node->left);
                if (node->right) level.push(node->right);
            }
            ++depth;                             // 本层弹完，深度加一
        }
        return depth;
    }
};
