// 解法三：用栈模拟前序遍历，靠中序指针判断何时该往右走，不用递归
class Solution {
public:
    TreeNode* buildTree(vector<int>& preorder, vector<int>& inorder) {
        if (preorder.empty()) return nullptr;
        stack<TreeNode*> st;
        TreeNode* root = new TreeNode(preorder[0]);
        st.push(root);
        int inIdx = 0;   // 中序里下一个尚未被认领的位置
        for (int i = 1; i < (int)preorder.size(); ++i) {
            TreeNode* node = st.top();
            if (node->val != inorder[inIdx]) {
                // 栈顶还没在中序里出现，说明新节点是它的左孩子
                node->left = new TreeNode(preorder[i]);
                st.push(node->left);
            } else {
                // 栈顶连续与中序吻合，说明左链走到底，回溯到第一个该有右孩子的祖先
                while (!st.empty() && st.top()->val == inorder[inIdx]) {
                    node = st.top();
                    st.pop();
                    ++inIdx;
                }
                node->right = new TreeNode(preorder[i]);
                st.push(node->right);
            }
        }
        return root;
    }
};
