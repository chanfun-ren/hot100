// 解法三：递归时把合法取值区间传下去，时间 O(n)，空间 O(h)
class Solution {
public:
    bool isValidBST(TreeNode* root) {
        return check(root, LLONG_MIN, LLONG_MAX);   // 用 long long 装哨兵，避免值正好是 INT_MIN 时溢出
    }

private:
    bool check(TreeNode* node, long long low, long long high) {
        if (!node) return true;
        if (node->val <= low || node->val >= high) return false;
        // 往左走只收紧上界，往右走只收紧下界，约束一趟传到底
        return check(node->left, low, node->val) && check(node->right, node->val, high);
    }
};
