// 解法一：区间 DP，时间 O(n²)，空间 O(n²)
class Solution {
public:
    string longestPalindrome(string s) {
        int n = (int)s.size();
        if (n < 2) return s;

        // dp[i][j] 表示 s[i..j] 是否回文；先全部置 false，省掉大量显式赋值
        vector<vector<bool>> dp(n, vector<bool>(n, false));
        int start = 0, best = 1;
        for (int i = 0; i < n; ++i) dp[i][i] = true;

        // 必须按长度递增推：dp[i][j] 依赖左下角的 dp[i+1][j-1]，短区间要先算好
        for (int len = 2; len <= n; ++len) {
            for (int i = 0; i + len - 1 < n; ++i) {
                int j = i + len - 1;
                if (s[i] != s[j]) continue;
                // 长度 1、2 时内部是空串或单字符，一定是回文
                dp[i][j] = (len <= 2) ? true : dp[i + 1][j - 1];
                if (dp[i][j] && len > best) {
                    best = len;
                    start = i;
                }
            }
        }
        return s.substr(start, best);
    }
};
