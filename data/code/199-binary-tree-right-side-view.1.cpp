// 解法一：BFS 层序遍历，每层的最后一个节点就是从右侧看到的节点
class Solution {
public:
    vector<int> rightSideView(TreeNode* root) {
        vector<int> view;
        if (root == nullptr) return view;
        queue<TreeNode*> level;
        level.push(root);
        while (!level.empty()) {
            int width = (int)level.size();   // 先定住本层宽度，循环中队列还会变长
            for (int i = 0; i < width; ++i) {
                TreeNode* node = level.front();
                level.pop();
                if (i == width - 1) view.push_back(node->val);  // 本层最右
                if (node->left) level.push_back(node->left);
                if (node->right) level.push_back(node->right);
            }
        }
        return view;
    }
};
