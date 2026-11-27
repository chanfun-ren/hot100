// 解法二：DP + 哈希集合，时间 O(n·L²)，空间 O(n + 词典总字符数)
class Solution {
public:
    bool wordBreak(string s, vector<string>& wordDict) {
        unordered_set<string> dict(wordDict.begin(), wordDict.end());
        int n = (int)s.size();
        int maxLen = 0;
        for (const string& w : wordDict) {
            maxLen = max(maxLen, (int)w.size());
        }
        vector<char> dp(n + 1, 0);
        dp[0] = 1;                              // 空串天然可切分
        for (int i = 1; i <= n; ++i) {
            // 固定终点 i，倒着枚举最后一段的长度；长度超过 maxLen 的子串不可能是词
            for (int len = 1; len <= maxLen && len <= i; ++len) {
                if (dp[i - len] && dict.count(s.substr(i - len, len))) {
                    dp[i] = 1;
                    break;
                }
            }
        }
        return dp[n];
    }
};
