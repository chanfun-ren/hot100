// 解法一：逐位扩展，每层把上一层的结果整体铺开，时间 O(n·4ⁿ)，空间 O(n·4ⁿ)
class Solution {
public:
    vector<string> letterCombinations(string digits) {
        if (digits.empty()) return {};
        const vector<string> keys = {"", "", "abc", "def", "ghi", "jkl", "mno", "pqrs", "tuv", "wxyz"};
        vector<string> res = {""};                    // 0 个数字时的中间结果
        for (char digit : digits) {
            const string& letters = keys[digit - '0'];
            vector<string> next;
            next.reserve(res.size() * letters.size());
            for (const string& prefix : res) {
                for (char letter : letters) {
                    next.push_back(prefix + letter);
                }
            }
            res.swap(next);                           // 整层替换，不在遍历 res 的同时往里塞
        }
        return res;
    }
};
