// 解法一：DFS 递归，把节点按深度塞进对应的桶，时间 O(n)，空间 O(h)+O(n)
class Solution {
public:
    vector<vector<int>> levelOrder(TreeNode* root) {
        vector<vector<int>> levels;
        dfs(root, 0, levels);
        return levels;
    }

private:
    void dfs(TreeNode* node, int depth, vector<vector<int>>& levels) {
        if (!node) return;
        // 第一次触到第 depth 层时，桶的数量刚好等于 depth，补一个空桶
        if (depth == (int)levels.size()) levels.push_back({});
        levels[depth].push_back(node->val);
        dfs(node->left, depth + 1, levels);
        dfs(node->right, depth + 1, levels);
    }
};
