// 解法二：迭代中序，弹出第 k 个节点立刻返回，时间 O(h+k)，空间 O(h)
class Solution {
public:
    int kthSmallest(TreeNode* root, int k) {
        stack<TreeNode*> path;
        TreeNode* cur = root;
        while (cur || !path.empty()) {
            while (cur) {              // 一路向左，栈里压的是「根还没访问」的那条链
                path.push(cur);
                cur = cur->left;
            }
            cur = path.top();
            path.pop();
            if (--k == 0) return cur->val;   // 出栈顺序就是中序，也就是升序
            cur = cur->right;
        }
        return -1;   // 题目保证 k 合法，不会走到这里
    }
};
