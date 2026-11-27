// 解法三：Morris 遍历，时间 O(n)，空间 O(1)
class Solution {
public:
    vector<int> inorderTraversal(TreeNode* root) {
        vector<int> res;
        TreeNode* cur = root;
        while (cur) {
            if (!cur->left) {
                // 没有左子树，当前节点就是最左的，直接访问后转右
                res.push_back(cur->val);
                cur = cur->right;
                continue;
            }
            // 找左子树的最右节点（当前节点的中序前驱）
            TreeNode* pre = cur->left;
            while (pre->right && pre->right != cur) pre = pre->right;
            if (!pre->right) {
                pre->right = cur;   // 第一次到访：建回程线索，继续往左
                cur = cur->left;
            } else {
                pre->right = nullptr;   // 第二次到访：拆线索，访问 cur，转右
                res.push_back(cur->val);
                cur = cur->right;
            }
        }
        return res;
    }
};
