// 解法三：先用 O(n^2) 打出「任意区间是否回文」的表，回溯时判定降为 O(1)
class Solution {
public:
    vector<vector<string>> partition(string s) {
        int n = (int)s.size();
        // pal[l][r] 为真表示 s[l..r] 是回文；按区间长度从小到大递推
        vector<vector<bool>> pal(n, vector<bool>(n, false));
        for (int r = 0; r < n; ++r)
            for (int l = r; l >= 0; --l)
                pal[l][r] = (s[l] == s[r]) && (r - l < 2 || pal[l + 1][r - 1]);
        vector<vector<string>> res;
        vector<string> path;
        dfs(s, 0, pal, path, res);
        return res;
    }

private:
    void dfs(const string& s, int start, const vector<vector<bool>>& pal,
             vector<string>& path, vector<vector<string>>& res) {
        int n = (int)s.size();
        if (start == n) {
            res.push_back(path);
            return;
        }
        for (int end = start; end < n; ++end) {
            if (!pal[start][end]) continue;
            path.push_back(s.substr(start, end - start + 1));
            dfs(s, end + 1, pal, path, res);
            path.pop_back();
        }
    }
};
