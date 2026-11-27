// 解法二：自底向上 DP 数组，时间 O(n)，空间 O(n)
class Solution {
public:
    int climbStairs(int n) {
        if (n <= 2) {
            return n;
        }
        vector<int> dp(n + 1, 0);
        dp[1] = 1;
        dp[2] = 2;
        // 状态定义：dp[i] 是爬到第 i 阶的走法数
        // 转移方程：dp[i] = dp[i-1] + dp[i-2]
        for (int i = 3; i <= n; ++i) {
            dp[i] = dp[i - 1] + dp[i - 2];
        }
        return dp[n];
    }
};
