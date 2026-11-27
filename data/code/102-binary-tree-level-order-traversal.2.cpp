// 解法二：BFS + 每轮冻结队列宽度，时间 O(n)，空间 O(w)
class Solution {
public:
    vector<vector<int>> levelOrder(TreeNode* root) {
        vector<vector<int>> levels;
        if (!root) return levels;
        queue<TreeNode*> q;
        q.push(root);
        while (!q.empty()) {
            int width = (int)q.size();   // 先量出本层节点数，循环中入队的都是下一层
            levels.push_back({});
            levels.back().reserve(width);
            for (int i = 0; i < width; ++i) {
                TreeNode* node = q.front();
                q.pop();
                levels.back().push_back(node->val);
                if (node->left) q.push(node->left);
                if (node->right) q.push(node->right);
            }
        }
        return levels;
    }
};
