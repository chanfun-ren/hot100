// 解法一：递归，时间 O(n)，空间 O(h)（h 为树高，最坏 O(n)）
class Solution {
public:
    vector<int> inorderTraversal(TreeNode* root) {
        vector<int> res;
        walk(root, res);   // 必须传引用，否则每层都拷贝一次结果数组
        return res;
    }
private:
    void walk(TreeNode* node, vector<int>& res) {
        if (!node) return;
        walk(node->left, res);
        res.push_back(node->val);
        walk(node->right, res);
    }
};
