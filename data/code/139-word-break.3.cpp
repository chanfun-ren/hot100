// 解法三：DP + 字典树，时间 O(n·L)，空间 O(词典总字符数 + n)
class Solution {
public:
    bool wordBreak(string s, vector<string>& wordDict) {
        vector<array<int, 26>> child(1);        // 下标 0 是根，0 表示「没有这个孩子」
        vector<char> isWord(1, 0);
        child[0].fill(0);
        for (const string& w : wordDict) {
            int node = 0;
            for (char ch : w) {
                int c = ch - 'a';
                if (child[node][c] == 0) {
                    child[node][c] = (int)child.size();
                    array<int, 26> fresh{};
                    child.push_back(fresh);
                    isWord.push_back(0);
                }
                node = child[node][c];
            }
            isWord[node] = 1;
        }
        int n = (int)s.size();
        vector<char> dp(n + 1, 0);
        dp[0] = 1;
        for (int i = 0; i < n; ++i) {
            if (!dp[i]) continue;               // 这个前缀都切不出来，不必从它出发
            int node = 0;
            for (int j = i; j < n; ++j) {
                node = child[node][s[j] - 'a'];
                if (node == 0) break;           // 前缀对不上，再往后走也没用
                if (isWord[node]) dp[j + 1] = 1;
            }
        }
        return dp[n];
    }
};
