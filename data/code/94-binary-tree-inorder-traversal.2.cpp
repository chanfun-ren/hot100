// 解法二：迭代 + 显式栈，时间 O(n)，空间 O(h)
class Solution {
public:
    vector<int> inorderTraversal(TreeNode* root) {
        vector<int> res;
        stack<TreeNode*> path;
        TreeNode* cur = root;
        // cur 非空说明还要一路向左；栈非空说明还有祖先的左子树待访问
        while (cur || !path.empty()) {
            while (cur) {
                path.push(cur);   // 沿途节点都是「左子树还没处理完」的祖先
                cur = cur->left;
            }
            cur = path.top();
            path.pop();
            res.push_back(cur->val);   // 左子树已处理完，访问根
            cur = cur->right;          // 再转向右子树
        }
        return res;
    }
};
