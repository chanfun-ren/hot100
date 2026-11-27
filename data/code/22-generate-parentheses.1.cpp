// 解法一：先枚举长度 2n 的所有括号串，再逐个校验，时间 O(n·4ⁿ)，空间 O(n) 递归栈
class Solution {
public:
    vector<string> generateParenthesis(int n) {
        vector<string> res;
        string path;
        enumerate(n, path, res);
        return res;
    }

private:
    void enumerate(int n, string& path, vector<string>& res) {
        if ((int)path.size() == 2 * n) {
            if (isValid(path)) res.push_back(path);
            return;
        }
        path.push_back('(');
        enumerate(n, path, res);
        path.pop_back();
        path.push_back(')');
        enumerate(n, path, res);
        path.pop_back();
    }

    bool isValid(const string& s) {
        int balance = 0;
        for (char bracket : s) {
            balance += (bracket == '(') ? 1 : -1;
            if (balance < 0) return false;   // 前缀出现右括号多于左括号，立刻判死
        }
        return balance == 0;                 // 收尾必须配平
    }
};
