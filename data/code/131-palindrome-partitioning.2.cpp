// 解法二：回溯切分，只有回文前缀才继续往下切，非回文前缀直接剪掉整棵子树
class Solution {
public:
    vector<vector<string>> partition(string s) {
        vector<vector<string>> res;
        vector<string> path;
        dfs(s, 0, path, res);
        return res;
    }

private:
    void dfs(const string& s, int start, vector<string>& path, vector<vector<string>>& res) {
        if (start == (int)s.size()) {   // 整串切完，path 就是一种合法划分
            res.push_back(path);
            return;
        }
        for (int end = start; end < (int)s.size(); ++end) {
            if (!isPalindrome(s, start, end)) continue;
            path.push_back(s.substr(start, end - start + 1));
            dfs(s, end + 1, path, res);
            path.pop_back();
        }
    }

    bool isPalindrome(const string& s, int l, int r) {
        while (l < r) {
            if (s[l++] != s[r--]) return false;
        }
        return true;
    }
};
