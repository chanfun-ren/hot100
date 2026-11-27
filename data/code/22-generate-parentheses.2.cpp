// 解法二：双计数器回溯，只生成本来就合法的前缀，时间 O(n·Catalan(n))，空间 O(n)
class Solution {
public:
    vector<string> generateParenthesis(int n) {
        vector<string> res;
        string path;
        dfs(n, 0, 0, path, res);
        return res;
    }

private:
    void dfs(int n, int open, int close, string& path, vector<string>& res) {
        if ((int)path.size() == 2 * n) {
            res.push_back(path);             // 走到这里的一定是合法串
            return;
        }
        if (open < n) {                      // 左括号还没用满
            path.push_back('(');
            dfs(n, open + 1, close, path, res);
            path.pop_back();
        }
        if (close < open) {                  // 右括号不能超过已有的左括号，否则前缀就废了
            path.push_back(')');
            dfs(n, open, close + 1, path, res);
            path.pop_back();
        }
    }
};
