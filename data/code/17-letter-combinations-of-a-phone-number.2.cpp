// 解法二：递归拼接，f(i) 返回从第 i 位开始的所有后缀串，时间 O(n·4ⁿ)，空间 O(n·4ⁿ)
class Solution {
public:
    vector<string> letterCombinations(string digits) {
        if (digits.empty()) return {};                // 空串要返回空数组，而不是含一个空串的数组
        const vector<string> keys = {"", "", "abc", "def", "ghi", "jkl", "mno", "pqrs", "tuv", "wxyz"};
        return build(digits, 0, keys);
    }

private:
    vector<string> build(const string& digits, int index, const vector<string>& keys) {
        if (index == (int)digits.size()) return {""};   // 空后缀只有一种拼法：什么也不加
        vector<string> suffixes = build(digits, index + 1, keys);
        const string& letters = keys[digits[index] - '0'];
        vector<string> res;
        res.reserve(letters.size() * suffixes.size());
        for (char letter : letters) {
            for (const string& suffix : suffixes) {
                res.push_back(letter + suffix);
            }
        }
        return res;
    }
};
