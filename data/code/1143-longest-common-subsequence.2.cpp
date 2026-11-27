// 解法二：滚动数组（推荐），时间 O(mn)，空间 O(min(m, n))
class Solution {
public:
    int longestCommonSubsequence(string text1, string text2) {
        // 让较短的串做列，额外空间就是 O(min(m, n))
        if (text2.size() > text1.size()) swap(text1, text2);
        int n = (int)text2.size();

        // dp[j]：处理到当前 text1 前缀时，与 text2 前 j 个字符的 LCS 长度
        vector<int> dp(n + 1, 0);

        for (char c : text1) {
            int diagonal = 0;  // 上一行的 dp[j-1]，即二维表里的左上角
            for (int j = 1; j <= n; ++j) {
                int upper = dp[j];  // 覆盖前它还是上一行的 dp[i-1][j]
                if (c == text2[j - 1]) {
                    dp[j] = diagonal + 1;  // 末尾配对，从左上角转移过来
                } else {
                    dp[j] = max(upper, dp[j - 1]);  // 上边与本行左边取大；dp[j-1] 已是本行
                }
                diagonal = upper;  // 为下一列准备好左上角
            }
        }
        return dp[n];
    }
};
