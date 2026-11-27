// 解法二：根前缀和 + 哈希表，一次 DFS 数完所有路径
class Solution {
public:
    int pathSum(TreeNode* root, int targetSum) {
        unordered_map<long long, int> prefixCount;
        prefixCount[0] = 1;   // 空前缀，让「从根开始」的路径也能被数到
        return walk(root, 0, targetSum, prefixCount);
    }

private:
    int walk(TreeNode* node, long long prefix, int target,
             unordered_map<long long, int>& prefixCount) {
        if (node == nullptr) return 0;
        prefix += node->val;
        int total = 0;
        // 先查再存：之前出现过 prefix - target，说明那之后到这里的这段和等于 target
        auto it = prefixCount.find(prefix - target);
        if (it != prefixCount.end()) total = it->second;
        ++prefixCount[prefix];
        total += walk(node->left, prefix, target, prefixCount);
        total += walk(node->right, prefix, target, prefixCount);
        --prefixCount[prefix];   // 离开这棵子树，它的前缀不能再影响别的分支
        return total;
    }
};
