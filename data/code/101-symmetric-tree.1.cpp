// 解法一：队列成对弹出、镜像位置成对入队，时间 O(n)，空间 O(n)
class Solution {
public:
    bool isSymmetric(TreeNode* root) {
        if (!root) return true;
        queue<TreeNode*> pairs;
        pairs.push(root->left);
        pairs.push(root->right);
        while (!pairs.empty()) {
            TreeNode* a = pairs.front();
            pairs.pop();
            TreeNode* b = pairs.front();
            pairs.pop();
            if (!a && !b) continue;                    // 这一对都是空，后面还有别的对要查
            if (!a || !b || a->val != b->val) return false;
            pairs.push(a->left);                       // 镜像位置：a 的左配 b 的右
            pairs.push(b->right);
            pairs.push(a->right);                      // a 的右配 b 的左
            pairs.push(b->left);
        }
        return true;
    }
};
