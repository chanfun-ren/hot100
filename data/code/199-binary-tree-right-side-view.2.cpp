// 解法二：DFS 先右后左，每个深度第一次被访问的节点必定是该层最右节点
class Solution {
public:
    vector<int> rightSideView(TreeNode* root) {
        vector<int> view;
        walk(root, 0, view);
        return view;
    }

private:
    void walk(TreeNode* node, int depth, vector<int>& view) {
        if (node == nullptr) return;
        if (depth == (int)view.size()) {   // 这一层还没被记录过，当前就是最右
            view.push_back(node->val);
        }
        walk(node->right, depth + 1, view);
        walk(node->left, depth + 1, view);
    }
};
