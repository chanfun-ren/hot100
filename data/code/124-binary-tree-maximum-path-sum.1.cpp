// 解法一：枚举每个节点作为路径最高点，时间 O(n²) 最坏，空间 O(h)
class Solution {
public:
    int maxPathSum(TreeNode* root) {
        int best = root->val;
        stack<TreeNode*> pending;
        pending.push(root);
        while (!pending.empty()) {
            TreeNode* node = pending.top();
            pending.pop();
            int left = max(0, maxDown(node->left));    // 负数分支不如不走
            int right = max(0, maxDown(node->right));
            best = max(best, node->val + left + right);  // 以 node 为最高点拐弯
            if (node->left) pending.push(node->left);
            if (node->right) pending.push(node->right);
        }
        return best;
    }
private:
    // 以 node 为起点、只向一侧走能拿到的最大和
    int maxDown(TreeNode* node) {
        if (!node) return 0;
        return node->val + max(0, max(maxDown(node->left), maxDown(node->right)));
    }
};
