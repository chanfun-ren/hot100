// 解法一：二维 DP，时间 O(mn)，空间 O(mn)
class Solution {
public:
    int longestCommonSubsequence(string text1, string text2) {
        int m = (int)text1.size(), n = (int)text2.size();
        // dp[i][j]：text1 前 i 个字符与 text2 前 j 个字符的最长公共子序列长度
        vector<vector<int>> dp(m + 1, vector<int>(n + 1, 0));  // 第 0 行/列代表空串

        for (int i = 1; i <= m; ++i) {
            for (int j = 1; j <= n; ++j) {
                if (text1[i - 1] == text2[j - 1]) {
                    dp[i][j] = dp[i - 1][j - 1] + 1;  // 末尾配对，问题缩到左上角
                } else {
                    dp[i][j] = max(dp[i - 1][j], dp[i][j - 1]);  // 至少有一个末尾字符用不上
                }
            }
        }
        return dp[m][n];
    }
};
