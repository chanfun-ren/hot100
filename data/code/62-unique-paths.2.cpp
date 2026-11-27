// 解法二：一维滚动数组，时间 O(m·n)，空间 O(n)
class Solution {
public:
    int uniquePaths(int m, int n) {
        vector<int> dp(n, 1);           // 初始是第 0 行：每格都只有一条路
        for (int i = 1; i < m; ++i) {
            for (int j = 1; j < n; ++j) {
                // 更新前 dp[j] 是上一行（上方），dp[j-1] 已更新成本行（左方）
                dp[j] += dp[j - 1];
            }
        }
        return dp[n - 1];
    }
};
