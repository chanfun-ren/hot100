// 解法一：先枚举全部 2^(n-1) 种切法，再逐段检验是否回文
class Solution {
public:
    vector<vector<string>> partition(string s) {
        int n = (int)s.size();
        vector<vector<string>> res;
        for (int mask = 0; mask < (1 << (n - 1)); ++mask) {
            vector<string> parts;
            int start = 0;
            bool valid = true;
            for (int i = 0; i < n && valid; ++i) {
                // mask 的第 i 位为 1 表示在 s[i] 之后切一刀
                if (i == n - 1 || ((mask >> i) & 1)) {
                    string piece = s.substr(start, i - start + 1);
                    if (!isPalindrome(piece)) valid = false;
                    parts.push_back(piece);
                    start = i + 1;
                }
            }
            if (valid) res.push_back(parts);
        }
        return res;
    }

private:
    bool isPalindrome(const string& t) {
        int l = 0;
        int r = (int)t.size() - 1;
        while (l < r) {
            if (t[l++] != t[r--]) return false;
        }
        return true;
    }
};
