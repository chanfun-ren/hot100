// 解法一：动态规划，时间 O(n)，空间 O(n)
class Solution {
public:
    int longestValidParentheses(string s) {
        int n = (int)s.size();
        int best = 0;
        // dp[i] 表示以 s[i] 结尾的最长有效括号子串长度
        vector<int> dp(n, 0);
        for (int i = 1; i < n; ++i) {
            if (s[i] != ')') continue;              // 只有右括号才可能成为有效串的结尾
            if (s[i - 1] == '(') {
                // 形如 "()"：长度 2，再接上前一位之前已经算好的有效串
                dp[i] = 2 + (i >= 2 ? dp[i - 2] : 0);
            } else {
                // 形如 "))"：跳过以 i-1 结尾的有效串，看它前面那个字符能否与 s[i] 配对
                int open = i - 1 - dp[i - 1];
                if (open >= 0 && s[open] == '(') {
                    dp[i] = dp[i - 1] + 2 + (open >= 1 ? dp[open - 1] : 0);
                }
            }
            best = max(best, dp[i]);
        }
        return best;
    }
};
