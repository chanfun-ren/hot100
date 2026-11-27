// 解法一：完全背包 DP，时间 O(n√n)，空间 O(n)
class Solution {
public:
    int numSquares(int n) {
        const int INF = n + 1;                  // 全用 1 也能凑出 n，合法答案一定小于 n + 1
        vector<int> dp(n + 1, INF);
        dp[0] = 0;
        for (int j = 1; j * j <= n; ++j) {
            int square = j * j;
            // 正序枚举容量：dp[i - square] 可能刚被同一枚平方数更新过，允许重复取
            for (int i = square; i <= n; ++i) {
                dp[i] = min(dp[i], dp[i - square] + 1);
            }
        }
        return dp[n];
    }
};
