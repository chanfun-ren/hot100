// 解法二：父指针哈希 + 祖先标记，时间 O(n)，空间 O(n)
class Solution {
public:
    TreeNode* lowestCommonAncestor(TreeNode* root, TreeNode* p, TreeNode* q) {
        unordered_map<TreeNode*, TreeNode*> parent;    // 节点 -> 父节点
        parent[root] = nullptr;
        stack<TreeNode*> pending;
        pending.push(root);
        while (!parent.count(p) || !parent.count(q)) {  // p、q 都登记过就停
            TreeNode* node = pending.top();
            pending.pop();
            if (node->left) {
                parent[node->left] = node;
                pending.push(node->left);
            }
            if (node->right) {
                parent[node->right] = node;
                pending.push(node->right);
            }
        }
        unordered_set<TreeNode*> onPathP;               // p 到根这条链上的所有节点
        for (TreeNode* cur = p; cur; cur = parent[cur]) onPathP.insert(cur);
        for (TreeNode* cur = q; cur; cur = parent[cur]) {
            if (onPathP.count(cur)) return cur;         // q 往上遇到的第一个交点
        }
        return nullptr;
    }
};
