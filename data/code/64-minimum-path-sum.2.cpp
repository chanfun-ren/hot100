// 解法二：一维滚动数组，时间 O(m·n)，空间 O(n)
class Solution {
public:
    int minPathSum(vector<vector<int>>& grid) {
        int m = (int)grid.size(), n = (int)grid[0].size();
        vector<int> dp(n, 0);
        dp[0] = grid[0][0];
        for (int j = 1; j < n; ++j) dp[j] = dp[j - 1] + grid[0][j];   // 第 0 行的前缀和
        for (int i = 1; i < m; ++i) {
            dp[0] += grid[i][0];                                     // 第 0 列只能一路往下加
            for (int j = 1; j < n; ++j) {
                // 更新前 dp[j] 是上方，dp[j-1] 已更新为本行左方
                dp[j] = min(dp[j], dp[j - 1]) + grid[i][j];
            }
        }
        return dp[n - 1];
    }
};
