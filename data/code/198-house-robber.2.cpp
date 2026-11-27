// 解法二：自底向上 DP 数组，时间 O(n)，空间 O(n)
class Solution {
public:
    int rob(vector<int>& nums) {
        int n = (int)nums.size();
        vector<int> dp(n + 1, 0);
        // 状态定义：dp[i] 是「前 i 间房」能偷到的最大金额，不是「以第 i 间收尾」
        // 转移方程：dp[i] = max(dp[i-1], dp[i-2] + nums[i-1])
        if (n >= 1) {
            dp[1] = nums[0];
        }
        for (int i = 2; i <= n; ++i) {
            dp[i] = max(dp[i - 1], dp[i - 2] + nums[i - 1]);
        }
        return dp[n];
    }
};
