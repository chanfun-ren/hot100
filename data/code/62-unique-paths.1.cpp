// 解法一：二维 DP，时间 O(m·n)，空间 O(m·n)
class Solution {
public:
    int uniquePaths(int m, int n) {
        // 第一行、第一列上的格子都只有一条路（只能一直向右或一直向下）
        vector<vector<int>> dp(m, vector<int>(n, 1));
        for (int i = 1; i < m; ++i) {
            for (int j = 1; j < n; ++j) {
                dp[i][j] = dp[i - 1][j] + dp[i][j - 1];   // 从上方来 + 从左方来
            }
        }
        return dp[m - 1][n - 1];
    }
};
