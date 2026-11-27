// 解法一：递归取中点，但每次把子数组切片拷贝一份，时间 O(n log n)，空间 O(n)
class Solution {
public:
    TreeNode* sortedArrayToBST(vector<int>& nums) {
        if (nums.empty()) return nullptr;
        int mid = (int)nums.size() / 2;
        TreeNode* root = new TreeNode(nums[mid]);
        // 这里各拷出一份新数组，递归里就不用再传下标区间了
        vector<int> leftPart(nums.begin(), nums.begin() + mid);
        vector<int> rightPart(nums.begin() + mid + 1, nums.end());
        root->left = sortedArrayToBST(leftPart);
        root->right = sortedArrayToBST(rightPart);
        return root;
    }
};
