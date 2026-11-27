// 解法一：朴素 DP，dp[i] 表示以 nums[i] 结尾的最长严格递增子序列长度，时间 O(n²)，空间 O(n)
class Solution {
public:
    int lengthOfLIS(vector<int>& nums) {
        int n = (int)nums.size();
        vector<int> dp(n, 1);      // 每个元素自身就是长度 1 的递增子序列
        int longest = 0;
        for (int i = 0; i < n; ++i) {
            for (int j = 0; j < i; ++j) {
                if (nums[j] < nums[i]) {
                    dp[i] = max(dp[i], dp[j] + 1);   // 把 nums[i] 接在以 j 结尾的最优解后面
                }
            }
            longest = max(longest, dp[i]);
        }
        return longest;            // n == 0 时循环不执行，返回 0
    }
};
