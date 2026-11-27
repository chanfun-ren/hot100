// 解法三：完全背包 DP，时间 O(amount·k)，空间 O(amount)
class Solution {
public:
    int coinChange(vector<int>& coins, int amount) {
        const int INF = amount + 1;                 // 最多用 amount 枚，故哨兵一定大于任何合法答案
        vector<int> dp(amount + 1, INF);
        dp[0] = 0;
        for (int c : coins) {
            // 正序枚举：dp[i - c] 可能刚被这枚硬币更新过，等价于允许重复使用
            for (int i = c; i <= amount; ++i) {
                dp[i] = min(dp[i], dp[i - c] + 1);
            }
        }
        return dp[amount] == INF ? -1 : dp[amount];
    }
};
