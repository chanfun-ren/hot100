// 解法三：利用「( A ) B」的唯一分解做递推，时间 O(n²·Catalan(n))，空间 O(n·Catalan(n))
class Solution {
public:
    vector<string> generateParenthesis(int n) {
        // dp[k]：k 对括号的全部合法串。任何非空合法串都能唯一拆成 ( A ) B
        vector<vector<string>> dp(n + 1);
        dp[0] = {""};                                  // 0 对括号只有空串

        for (int pairs = 1; pairs <= n; ++pairs) {
            for (int insidePairs = 0; insidePairs < pairs; ++insidePairs) {
                int afterPairs = pairs - 1 - insidePairs;   // 去掉外层那一对，剩下按 A、B 分
                for (const string& inside : dp[insidePairs]) {
                    for (const string& after : dp[afterPairs]) {
                        dp[pairs].push_back("(" + inside + ")" + after);
                    }
                }
            }
        }
        return dp[n];
    }
};
