// 解法二：滚动数组（推荐），时间 O(mn)，空间 O(min(m, n))
class Solution {
public:
    int minDistance(string word1, string word2) {
        // 让较短的串做列：编辑距离关于两个串对称，交换不影响答案
        if (word2.size() > word1.size()) swap(word1, word2);
        int n = (int)word2.size();

        // dp[j] 在每一行开始前代表 dp[i-1][j]，行内被原地改写成 dp[i][j]
        vector<int> dp(n + 1);
        for (int j = 1; j <= n; ++j) dp[j] = j;  // 第 0 行：空串插入 n 次

        for (int i = 1; i <= (int)word1.size(); ++i) {
            int diagonal = dp[0];  // 覆盖前的 dp[0]，即 dp[i-1][0]，也就是 j=1 的左上角
            dp[0] = i;             // 第 i 行第 0 列：删掉前 i 个字符
            for (int j = 1; j <= n; ++j) {
                int upper = dp[j];       // 覆盖前是上一行的 dp[i-1][j]
                int leftUp = diagonal;   // dp[i-1][j-1]
                diagonal = upper;        // 为下一列准备新的左上角
                if (word1[i - 1] == word2[j - 1]) {
                    dp[j] = leftUp;
                } else {
                    dp[j] = 1 + min(dp[j - 1], min(upper, leftUp));
                }
            }
        }
        return dp[n];
    }
};
