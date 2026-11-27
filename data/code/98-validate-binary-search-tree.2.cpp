// 解法二：中序遍历必须严格递增，迭代栈实现，时间 O(n)，空间 O(h)
class Solution {
public:
    bool isValidBST(TreeNode* root) {
        stack<TreeNode*> path;
        TreeNode* cur = root;
        TreeNode* prev = nullptr;
        while (cur || !path.empty()) {
            while (cur) {
                path.push(cur);
                cur = cur->left;
            }
            cur = path.top();
            path.pop();
            // 中序第 i 个必须严格小于第 i+1 个，相等说明有重复值，同样不合法
            if (prev && prev->val >= cur->val) return false;
            prev = cur;
            cur = cur->right;
        }
        return true;
    }
};
