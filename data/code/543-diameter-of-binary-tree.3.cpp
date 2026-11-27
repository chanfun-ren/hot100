// 解法三：显式栈做后序遍历，靠 map 存高度，不递归，时间 O(n)，空间 O(n)
class Solution {
public:
    int diameterOfBinaryTree(TreeNode* root) {
        if (!root) return 0;
        unordered_map<TreeNode*, int> subtreeHeight;   // 节点 -> 子树高度（节点个数）
        stack<pair<TreeNode*, bool>> st;
        st.push({root, false});
        int best = 0;
        while (!st.empty()) {
            auto [node, childrenDone] = st.top();
            st.pop();
            if (!childrenDone) {
                st.push({node, true});                 // 留一个「孩子已算完」的标记在栈里
                if (node->right) st.push({node->right, false});
                if (node->left) st.push({node->left, false});
                continue;
            }
            // 走到这里说明两个孩子的高度都已经存进 map（叶子取 0）
            int leftH = node->left ? subtreeHeight[node->left] : 0;
            int rightH = node->right ? subtreeHeight[node->right] : 0;
            subtreeHeight[node] = 1 + max(leftH, rightH);
            best = max(best, leftH + rightH);
        }
        return best;
    }
};
