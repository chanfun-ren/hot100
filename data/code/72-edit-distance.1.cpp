// 解法一：二维 DP 填表，时间 O(mn)，空间 O(mn)
class Solution {
public:
    int minDistance(string word1, string word2) {
        int m = (int)word1.size(), n = (int)word2.size();
        // dp[i][j]：把 word1 前 i 个字符改成 word2 前 j 个字符的最少操作数
        vector<vector<int>> dp(m + 1, vector<int>(n + 1, 0));

        for (int i = 0; i <= m; ++i) dp[i][0] = i;  // 全部删掉
        for (int j = 0; j <= n; ++j) dp[0][j] = j;  // 从空串逐个插入

        for (int i = 1; i <= m; ++i) {
            for (int j = 1; j <= n; ++j) {
                if (word1[i - 1] == word2[j - 1]) {
                    dp[i][j] = dp[i - 1][j - 1];  // 末尾相同，白捡一个字符，不付代价
                } else {
                    // 三个邻居分别是：替换、删除 word1 的末字符、往 word1 末尾插入
                    dp[i][j] = 1 + min(dp[i - 1][j - 1],
                                  min(dp[i - 1][j], dp[i][j - 1]));
                }
            }
        }
        return dp[m][n];
    }
};
