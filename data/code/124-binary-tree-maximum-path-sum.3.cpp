// 解法三：显式栈后序 + 哈希表存单边和，时间 O(n)，空间 O(n)
class Solution {
public:
    int maxPathSum(TreeNode* root) {
        unordered_map<TreeNode*, int> down;            // 节点 -> 向下的最大单边和
        int best = root->val;
        stack<pair<TreeNode*, bool>> pending;          // second 为 true 表示两个孩子都算完了
        pending.push({root, false});
        while (!pending.empty()) {
            TreeNode* node = pending.top().first;
            bool childrenReady = pending.top().second;
            pending.pop();
            if (!node) continue;
            if (!childrenReady) {
                pending.push({node, true});            // 先占住自己的后序位置
                pending.push({node->left, false});
                pending.push({node->right, false});
                continue;
            }
            int left = node->left ? max(0, down[node->left]) : 0;
            int right = node->right ? max(0, down[node->right]) : 0;
            best = max(best, node->val + left + right);
            down[node] = node->val + max(left, right);
        }
        return best;
    }
};
