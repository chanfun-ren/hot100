// 解法二：哈希表记下每个值的中序下标，把定位根从 O(n) 降到 O(1)
class Solution {
public:
    TreeNode* buildTree(vector<int>& preorder, vector<int>& inorder) {
        for (int i = 0; i < (int)inorder.size(); ++i) {
            position[inorder[i]] = i;   // 值 -> 中序下标
        }
        return build(preorder, 0, (int)preorder.size() - 1,
                     0, (int)inorder.size() - 1);
    }

private:
    unordered_map<int, int> position;
    TreeNode* build(vector<int>& preorder, int preL, int preR, int inL, int inR) {
        if (preL > preR) return nullptr;
        int mid = position[preorder[preL]];
        int leftSize = mid - inL;
        TreeNode* root = new TreeNode(preorder[preL]);
        root->left = build(preorder, preL + 1, preL + leftSize, inL, mid - 1);
        root->right = build(preorder, preL + leftSize + 1, preR, mid + 1, inR);
        return root;
    }
};
