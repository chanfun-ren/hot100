// 解法二：后序递归，返回单边最大向下和，时间 O(n)，空间 O(h)
class Solution {
public:
    int maxPathSum(TreeNode* root) {
        best = root->val;                              // 不能初始化为 0：全负数树会给出错误答案
        maxDown(root);
        return best;
    }
private:
    int best;
    // 返回以 node 为起点、只向一侧走的最大和；负数由调用方决定要不要
    int maxDown(TreeNode* node) {
        if (!node) return 0;
        int left = max(0, maxDown(node->left));        // 负数分支不如不走
        int right = max(0, maxDown(node->right));
        best = max(best, node->val + left + right);    // 在 node 处拐弯的路径
        return node->val + max(left, right);           // 交给父节点时只能选一侧
    }
};
