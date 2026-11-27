// 解法一：记忆化 DFS，时间 O(n·m·L)，空间 O(n)
class Solution {
public:
    bool wordBreak(string s, vector<string>& wordDict) {
        this->s = s;
        this->words = wordDict;
        memo.assign(s.size() + 1, -1);          // -1 没算过，0 切不动，1 能切
        return dfs(0);
    }
private:
    string s;
    vector<string> words;
    vector<int> memo;

    bool dfs(int pos) {
        if (pos == (int)s.size()) return true;  // 一路切到末尾，成功
        if (memo[pos] != -1) return memo[pos] == 1;
        for (const string& w : words) {
            // compare 在剩余长度不足时直接返回非零，不会越界
            if (s.compare(pos, w.size(), w) == 0 && dfs(pos + (int)w.size())) {
                memo[pos] = 1;
                return true;
            }
        }
        memo[pos] = 0;
        return false;
    }
};
