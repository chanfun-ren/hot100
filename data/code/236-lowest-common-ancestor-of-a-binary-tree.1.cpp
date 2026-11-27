// 解法一：分别求出 p、q 的根路径，再取最后一个公共节点，时间 O(n)，空间 O(n)
class Solution {
public:
    TreeNode* lowestCommonAncestor(TreeNode* root, TreeNode* p, TreeNode* q) {
        vector<TreeNode*> pathP;
        vector<TreeNode*> pathQ;
        findPath(root, p, pathP);
        findPath(root, q, pathQ);
        TreeNode* lca = nullptr;
        for (size_t i = 0; i < pathP.size() && i < pathQ.size(); ++i) {
            if (pathP[i] != pathQ[i]) break;      // 公共前缀到此为止
            lca = pathP[i];
        }
        return lca;
    }
private:
    bool findPath(TreeNode* node, TreeNode* target, vector<TreeNode*>& path) {
        if (!node) return false;
        path.push_back(node);
        if (node == target || findPath(node->left, target, path) || findPath(node->right, target, path))
            return true;
        path.pop_back();                          // 这条分支没找到目标，回溯时撤掉
        return false;
    }
};
