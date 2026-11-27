// 解法三：Morris 式原地展开，顺着 right 指针改结构，额外空间 O(1)
class Solution {
public:
    void flatten(TreeNode* root) {
        TreeNode* cur = root;
        while (cur != nullptr) {
            if (cur->left != nullptr) {
                // 左子树最右的节点，正是原右子树在先序里的前驱
                TreeNode* tail = cur->left;
                while (tail->right != nullptr) tail = tail->right;
                tail->right = cur->right;   // 把原右子树整段挂到它后面
                cur->right = cur->left;     // 左子树整体搬到右边
                cur->left = nullptr;
            }
            cur = cur->right;   // 现在 right 指向的是原左子树，继续往下
        }
    }
};
