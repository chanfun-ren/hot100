// 解法一：递归切分区间，每层都在中序里线性查找根的位置
class Solution {
public:
    TreeNode* buildTree(vector<int>& preorder, vector<int>& inorder) {
        return build(preorder, 0, (int)preorder.size() - 1,
                     inorder, 0, (int)inorder.size() - 1);
    }

private:
    TreeNode* build(vector<int>& preorder, int preL, int preR,
                    vector<int>& inorder, int inL, int inR) {
        if (preL > preR) return nullptr;
        int rootVal = preorder[preL];   // 前序首元素就是根
        int mid = inL;
        while (inorder[mid] != rootVal) ++mid;   // 根把中序切成左右两段
        int leftSize = mid - inL;
        TreeNode* root = new TreeNode(rootVal);
        root->left = build(preorder, preL + 1, preL + leftSize, inorder, inL, mid - 1);
        root->right = build(preorder, preL + leftSize + 1, preR, inorder, mid + 1, inR);
        return root;
    }
};
