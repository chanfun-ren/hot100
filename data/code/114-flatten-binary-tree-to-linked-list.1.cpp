// 解法一：前序遍历把节点收进数组，再按先序顺序串成右链
class Solution {
public:
    void flatten(TreeNode* root) {
        vector<TreeNode*> order;
        collect(root, order);
        for (int i = 1; i < (int)order.size(); ++i) {
            order[i - 1]->right = order[i];
            order[i - 1]->left = nullptr;
        }
        if (!order.empty()) {
            order.back()->left = nullptr;
            order.back()->right = nullptr;   // 尾节点必须断开，否则旧指针会指回树里
        }
    }

private:
    void collect(TreeNode* node, vector<TreeNode*>& order) {
        if (node == nullptr) return;
        order.push_back(node);
        collect(node->left, order);
        collect(node->right, order);
    }
};
