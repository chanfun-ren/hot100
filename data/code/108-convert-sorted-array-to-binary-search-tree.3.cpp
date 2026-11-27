// 解法三：两趟迭代——先按中点规则搭出骨架，再中序把有序值填进去，时间 O(n)，空间 O(n)
class Solution {
public:
    TreeNode* sortedArrayToBST(vector<int>& nums) {
        int n = (int)nums.size();
        if (n == 0) return nullptr;

        // 第一趟：只搭形状，节点值先占位。中点规则决定形状，与值无关
        using Task = pair<TreeNode*, pair<int, int>>;   // 节点 + 它负责的下标区间
        queue<Task> pending;
        TreeNode* root = new TreeNode(0);
        pending.push({root, {0, n - 1}});
        while (!pending.empty()) {
            TreeNode* node = pending.front().first;
            int lo = pending.front().second.first;
            int hi = pending.front().second.second;
            pending.pop();
            int mid = lo + (hi - lo) / 2;
            if (lo < mid) {                       // 区间里还有左半段才建左孩子
                node->left = new TreeNode(0);
                pending.push({node->left, {lo, mid - 1}});
            }
            if (mid < hi) {                       // 右半段同理
                node->right = new TreeNode(0);
                pending.push({node->right, {mid + 1, hi}});
            }
        }

        // 第二趟：骨架的中序遍历恰好按 0,1,...,n-1 的顺序走，把有序值依次填回即可
        stack<TreeNode*> path;
        TreeNode* cur = root;
        int next = 0;
        while (cur || !path.empty()) {
            while (cur) {
                path.push(cur);
                cur = cur->left;
            }
            cur = path.top();
            path.pop();
            cur->val = nums[next++];
            cur = cur->right;
        }
        return root;
    }
};
