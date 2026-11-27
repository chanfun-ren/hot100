// 解法三：回溯 DFS，只维护一条 path，时间 O(n·4ⁿ)，空间 O(n) 递归栈
class Solution {
public:
    vector<string> letterCombinations(string digits) {
        if (digits.empty()) return {};
        vector<string> res;
        string path;
        dfs(digits, 0, path, res);
        return res;
    }

private:
    // 下标就是数字本身，0 和 1 没有字母（本题保证 digits 只含 2 到 9）
    const vector<string> keys = {"", "", "abc", "def", "ghi", "jkl", "mno", "pqrs", "tuv", "wxyz"};

    void dfs(const string& digits, int index, string& path, vector<string>& res) {
        if (index == (int)digits.size()) {
            res.push_back(path);
            return;
        }
        for (char letter : keys[digits[index] - '0']) {
            path.push_back(letter);
            dfs(digits, index + 1, path, res);
            path.pop_back();          // 回滚，让下一个字母从干净的状态开始
        }
    }
};
